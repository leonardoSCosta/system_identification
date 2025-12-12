#include "radiobase.h"

#include <QDebug>
#include <QTime>

RadioBase::RadioBase()
{
  serial = new QSerialPort();
  config = new ConfiguracaoRadio;
  sensor_type=0;
  rcv_safetyerr_counter=0;
  buffer_maxed_counter=0;

  time = new QTime(QTime::currentTime());
  time->start();

  portConnections();
}

RadioBase::~RadioBase()
{
    if(serial->isOpen())
        serial->close();

    delete serial;
    delete config;
    delete time;
}

bool RadioBase::configureSerialPort()
{
    serial->setPortName(config->Porta);
    serial->setBaudRate(config->baudRate);
    serial->setDataBits(config->dataBits);
    serial->setParity(config->parity);
    serial->setStopBits(config->stopBits);
    serial->setFlowControl(config->flowControl);

   return openPort();
}

bool RadioBase::openPort()
{
    return serial->open(QIODevice::ReadWrite);
}

void RadioBase::closePort()
{
    if (serial->isOpen())
    {
        serial->close();
    }
}

ErrorCode RadioBase::readData(QByteArray &retPack)
{

    //while (serial->waitForReadyRead(10))
    //{
        retPack.append(serial->readAll());

//        qDebug() << retPack.size();
   // }

    return (this->decodePacket(retPack));
}

ErrorCode RadioBase::decodePacket(QByteArray &encodedPacket)
{
    const int byte_start = 6;
    int delim_pos =-1;
    int packet_size;
    int robotid;
    //char checksum = 0; O robo nao usa o checksum
    float a1,a2;//Variáveis utilizadas na conversão dos valores recebidos da odometria e sensor de corrente
    ErrorCode error_code = ErrorCode::NOPCKT_ERROR;

    const int INTERM_MAX_SIZE = 256;
    //const int SAFETY_THRESHOLD = 50;

    int safety_counter = 0;

    if (encodedPacket.size() > INTERM_MAX_SIZE )
    { //if buffer became too big, delete older packets - temporary - to be re-evaluated
        encodedPacket.remove(0,encodedPacket.size() - INTERM_MAX_SIZE); //remove older packets .... temporary
        buffer_maxed_counter++;
    }

    for( int i=0; i<encodedPacket.size()/32;++i){
        QByteArray new_encodedPacket = encodedPacket.mid(i*32,32);

        //while (encodedPacket.size() > 4)
        //{ //there's enough data to mean something
        safety_counter++; // The safety check is a measure to prevent the routine from getting stuck - it should never occur under normal conditions

        //desnecessário pois nunca chegará no 50
        //if (safety_counter > SAFETY_THRESHOLD)
        //{ //if safety counter reaches the threshold
        //    encodedPacket.clear();
        //    rcv_safetyerr_counter++;
        //    return SAFETY_THRESHOLD_ERROR;
        //}

        error_code = DelimiterFinder(new_encodedPacket, 0, delim_pos);//Procura o delimitador de inicio a partir do primeiro byte do pacote

        if(error_code != ErrorCode::NOPCKT_ERROR)//Checando se houve algum erro ao procurar o delimitador
        {
            return error_code;
        }

        if (delim_pos > 0) new_encodedPacket.remove(0,delim_pos); //discards garbage before the delimiter

        // packet_size is the size given by Length bytes + 1 byte delimiter + 2 bytes lenght + 1 byte checksum = Length + 4
        packet_size = (int)(new_encodedPacket[1]*256 + new_encodedPacket[2]) + 4;

        if (new_encodedPacket.size() < delim_pos + PREAMBLE_SIZE)//Pacote incompleto
        {
            error_code = ErrorCode::PACKET_INCOMPLETE;
            return error_code;
        }
        else if(new_encodedPacket.size() < (packet_size)) //the packet isn't complete
            return ErrorCode::PACKET_INCOMPLETE;


        if (new_encodedPacket.at(3) != static_cast<char>(0x90) )
        { // 0x90 indicates a packet sent from other radio
            encodedPacket.clear(); //erase data, unhandled type of packet
            return ErrorCode::OTHER_RADIO_PCKT;
        }
        //Aparentemente o checksum nao esta funcionando, por isso esta parte está comentada

        //        for(int n = delim_pos + 3; n < packet_size-1; n++)//calcula o valor do checksum para o pacote recebido
        //        {                                               //'delim_pos+3' é a posição do primeiro valor significativo do pacote (0x90)
        //            checksum += encodedPacket[n];
        //        }
        //        checksum = ~checksum;

        //        if(checksum != encodedPacket[packet_size-1])//'packet_size-1' é a posição onde está o valor do checksum
        //        {
        //            error_code = ErrorCode::CHECKSUM_ERROR;
        //            return error_code;
        //        }

        if (new_encodedPacket.at(byte_start) == static_cast<char>(0x62)
                && new_encodedPacket.at(packet_size-2) == static_cast<char>(0x65))//0x62 é o começo do pacote com os dados do robô e 0x65 é o final
        {
            robotid = new_encodedPacket[byte_start+2];
            if (robotid < PLAYERS_PER_SIDE && robotid >= 0)
            {

                //calculation of the battery level, according to the hardware of the main board
                battery_level[robotid] = (float)new_encodedPacket[byte_start+3] * 5.0f/4096.f * 11.f * 10.f;

                if((int)new_encodedPacket[byte_start+1] == 0x01)
                    kick_sensor[robotid] = true;//(int)encodedPacket[byte_start+1];
                else if((int)new_encodedPacket[byte_start+1] == 0x00)
                    kick_sensor[robotid] = false;

                //if (robotid == monitored_robotid)
                //{
                if(new_encodedPacket.at(byte_start+4) == static_cast<char>(sensor_type))
                { // type of sensor data received. 0=odometry, 1=current
                    if (sensor_type ==0)
                    {
                        a1=0;
                        a2=1.0f; //offset and scale multiplier for odometry - basically there's no conversion
                    }
                    else
                    {
                        a1=-37.5f;
                        a2=0.01831f;
                    }//offset and scale multiplier for the current sensor - values according to IC datasheet
                    //according to the datasheet the current is i = -37.5 + 0.01831*ADCRead

                    if (packet_size > byte_start + 20)
                    { //if packet is big enough to have full sensor data

                        //Atribuição do valor da odometria de cada motor
                        measured_1[robotid].append(a1 + a2 * (float)new_encodedPacket[byte_start+5]);
                        measured_2[robotid].append(a1 + a2 * (float)new_encodedPacket[byte_start+9]);
                        measured_3[robotid].append(a1 + a2 * (float)new_encodedPacket[byte_start+13]);
                        measured_4[robotid].append(a1 + a2 * (float)new_encodedPacket[byte_start+17]);
                        timeStamp.append(time->elapsed());


                        //                            if(measured_1.size() > 250 && measured_2.size() > 250 && measured_3.size()> 250 && measured_4.size()>250)
                        //                            {
                        //                                measured_1.removeFirst();
                        //                                measured_2.removeFirst();
                        //                                measured_3.removeFirst();
                        //                                measured_4.removeFirst();
                        //                                timeStamp.removeFirst();
                        //                            }

                    }
                }
                //}

                //checks if there are lost packets on the transmission
                rx_counter[robotid][0] = static_cast<int>(new_encodedPacket.at(packet_size-3));
                if ( (rx_counter[robotid][0] - rx_counter[robotid][1] > 1) && !(rx_counter[robotid][0] ==0 && rx_counter[robotid][1]==255) )
                {
                    int tmp1 = rx_counter[robotid][0] - rx_counter[robotid][1];
                    if (tmp1 < 0)
                        tmp1 +=255;
                    rx_lost[robotid] += tmp1;
                }
                rx_counter[robotid][1] = rx_counter[robotid][0];
            }
        }
    }
    encodedPacket.clear(); //delete the packet. Always needed after a packet has been processed
    return error_code;
}

ErrorCode RadioBase::DelimiterFinder(QByteArray & packet, int bytestart , int &delimiter_pos)
{

    for(int n = bytestart; n< packet.size(); n++){
        if(packet.at(n) == INIT_DELIMITER){
            delimiter_pos = n;
            return ErrorCode::NOPCKT_ERROR;
        }
    }

    return ErrorCode::DELIMITER_NOT_FOUND;

}

bool RadioBase::sendData(Atributos &robot/*QByteArray &encodedPacket*/)
{
    //this->mutex_radio.lock();

    QByteArray encodedPacket = this->RadioPacketize(robot);
    if (!serial->isOpen())return false;

    QDataStream stream(serial);
    stream << encodedPacket;
    // qDebug() << serial->errorString();
    serial->clearError();

    //this->mutex_radio.unlock();

    return true;
}

bool RadioBase::sendData(const QByteArray &pacote)
{
    if (!serial->isOpen())return false;

    QDataStream stream(serial);
    stream << pacote;

    return true;
}

void RadioBase::handleError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::ResourceError) closePort();
}

void RadioBase::portConnections()
{
    connect(serial, static_cast<void (QSerialPort::*)(QSerialPort::SerialPortError)>(&QSerialPort::error),
            this, &RadioBase::handleError);

}

void RadioBase::setConfig(const ConfiguracaoRadio pconfig)
{
//  memcpy(this->config, pconfig, sizeof(ConfiguracaoRadio));
  *config = pconfig;
}

QByteArray RadioBase::encodePacket(QByteArray &packet)
{

    unsigned char checksum=0;
    int packetsize = PREAMBLE_SIZE + packet.size() + 1;
    int packetlength = packetsize - 4;
    QByteArray encodedPacket;
    encodedPacket.resize(packetsize);

    //Preamble - Nordic RoboFei protocol v1.0
    encodedPacket[0] = INIT_DELIMITER; //delimiter
    encodedPacket[1] = (unsigned char)packetlength/256;;//Length MSB
    encodedPacket[2] = (unsigned char)packetlength;//Length LSB
    encodedPacket[3] = 0x10; //TX_request
    encodedPacket[4] = 0x0;//Frame ID (byte 5)
    encodedPacket[5]= packet[1]; //ID do robô destino

    for (int n=0; n<(int)packet.size();n++)//counts packet size
    {
        encodedPacket[PREAMBLE_SIZE + n] = packet[n];
    }

    //checksum calculation
    for (int n=3; n<encodedPacket.length();n++)
    {
        checksum += encodedPacket[n];
    }

    checksum = ~checksum;
    encodedPacket[packetsize -1] = checksum;


    return encodedPacket;
}

QByteArray RadioBase::RadioPacketize(Atributos &robot)
{
    QByteArray data_pack = QByteArray(PKT_SIZE, '\0');

    data_pack[PKT_BEGIN_P] = PKT_BEGIN;
    data_pack[PKT_END_P] = PKT_END;
    data_pack[PKT_COUNTER_P] = robot.radiotx_counter++;
    data_pack[FEEDBACK_P] = PKT_REQUEST_FEEDBACK; // sync_radio

    data_pack[ROLLER_V_P] = (unsigned char)robot.cmd_rollerspd;
    data_pack[ID_P] = (unsigned char)robot.id;
    data_pack[VX_P] = (unsigned char)robot.cmd_vx;
    data_pack[VY_P] = (unsigned char)robot.cmd_vy;
    data_pack[VW_P] = (unsigned char)robot.cmd_w;

    qint8 kickByte = 0;
    const quint8 minKick = 0, maxKick = 100;

    if (robot.kick == KICK_NONE)
    {
        kickByte = 0;
    }
    else
    {
        if (robot.kick == KICK_CUSTOM)
            kickByte |= DIRECT_KICK_bit;
        else if (robot.kick == CHIP_KICK_CUSTOM)
            kickByte |= CHIP_KICK_bit;

        kickByte = kickByte |
                   (KICK_STRENGTH_MASK &
                    qMax(qMin((quint8)robot.kickStrength, maxKick), minKick));
    }
    data_pack[KICK_CFG_P] = kickByte;

    // data_pack[THETA_LSB_P] = robot.theta & POSE_LOW_MASK;         // Theta LOW
    // data_pack[THETA_MSB_P] = (robot.theta & POSE_HIGH_MASK) >> 8; // Theta HIGH
    // data_pack[X_LSB_P] = robot.x & POSE_LOW_MASK;                 // X LOW
    // data_pack[X_MSB_P] = (robot.x & POSE_HIGH_MASK) >> 8;         // X HIGH
    // data_pack[Y_LSB_P] = robot.y & POSE_LOW_MASK;                 // Y LOW
    // data_pack[Y_MSB_P] = (robot.y & POSE_HIGH_MASK) >> 8;         // Y HIGH
    data_pack = encodePacket(data_pack);
    return data_pack;
}

