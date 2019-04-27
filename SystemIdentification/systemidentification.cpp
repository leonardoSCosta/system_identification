#include "systemidentification.h"
#include "ui_systemidentification.h"

systemidentification::systemidentification(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::systemidentification)
{
    ui->setupUi(this);

    rdRadio                  = new RadioBase;
    futbolEnvironment        = new AmbienteCampo;

    vConfigureInterface();
}

systemidentification::~systemidentification()
{
    delete ui;
}

void systemidentification::vConfigureInterface()
{
    //Network
    connect(ui->connectVision, &QPushButton::clicked, this, &systemidentification::vConnectNetwork);
    QList<QNetworkInterface> ifInterfaceLocal = QNetworkInterface::allInterfaces();
    for(auto & i : ifInterfaceLocal)
    {
        ui->networkInterfaceBox->addItem(i.humanReadableName());
    }
    //Network

    //Radio
    ui->sslrobocupPacket->setEnabled(false);
    connect(ui->connectRadio, &QPushButton::clicked, this, &systemidentification::vConnectRadio);
    connect(ui->refreshPort, &QPushButton::clicked, this, &systemidentification::vRefreshPorts);
    connect(rdRadio->serial, &QSerialPort::readyRead, this, &systemidentification::vGetSerialPortData);

    ui->serialPortBox->clear();
    ui->baudRateBox->clear();

    ui->baudRateBox->addItem(QStringLiteral("9600")  , QSerialPort::Baud9600);
    ui->baudRateBox->addItem(QStringLiteral("19200") , QSerialPort::Baud19200);
    ui->baudRateBox->addItem(QStringLiteral("38400") , QSerialPort::Baud38400);
    ui->baudRateBox->addItem(QStringLiteral("115200"), QSerialPort::Baud115200);
    ui->baudRateBox->addItem(QStringLiteral("230400"), 230400);
    ui->baudRateBox->setCurrentIndex(4);

    for(const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
    {
        QStringList list;
        list << info.portName();
        ui->serialPortBox->addItem(list.first(), list);
    }
    //Radio
}

void systemidentification::vUpdateField()
{

}

void systemidentification::vUpdateBall(SSL_DetectionFrame frameDeteccao, int nBola)
{

}

void systemidentification::vUpdateAlly(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo)
{

}

void systemidentification::vUpdateOponnent(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo)
{

}

void systemidentification::vUpdateGeometry(SSL_GeometryData frameGeometria, bool &tamanhoCampoMudou)
{

}

void systemidentification::vConnectNetwork()
{
    ui->connectVision->setText(QStringLiteral("Disconnect"));

    QList<QNetworkInterface> ifInterfaceLocal = QNetworkInterface::allInterfaces();

    QHostAddress haEnderecoGrupoVisao(ui->visionIP->text());
    udpSSLVision = new QUdpSocket(this);
    udpSSLVision->bind(QHostAddress::AnyIPv4, ui->visionPort->text().toInt(), QUdpSocket::ShareAddress);
    udpSSLVision->setMulticastInterface(ifInterfaceLocal.at(ui->networkInterfaceBox->currentIndex()));
    udpSSLVision->joinMulticastGroup(haEnderecoGrupoVisao);

    connect(udpSSLVision, &QUdpSocket::readyRead, this, &systemidentification::vProcessVision);

    ui->connectVision->disconnect(SIGNAL(clicked()));
    connect(ui->connectVision, &QPushButton::clicked, this, &systemidentification::vDisconnectNetwork);

    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(true);
}

void systemidentification::vDisconnectNetwork()
{
    ui->connectVision->setText("Connect");

    udpSSLVision->disconnect(SIGNAL(readyRead() ) );
    udpSSLVision->close();

    ui->connectVision->disconnect(SIGNAL(clicked()));
    connect(ui->connectVision, &QPushButton::clicked, this, &systemidentification::vConnectNetwork);

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(false);
}

void systemidentification::vProcessVision()
{

}

void systemidentification::vConnectSerialPort(const ConfiguracaoRadio &ConfiguracoesRadio)
{
    rdRadio->setConfig(&ConfiguracoesRadio);

    if(ConfiguracoesRadio.bConectar == true)
    {
        bool bRadioConectado = rdRadio->configureSerialPort();

        if(bRadioConectado == false)
            vGetRadioError(rdRadio->serial->errorString());
        else
        {
            vGetRadioError(QStringLiteral("Connected"));
        }
    }
    else
    {
        rdRadio->closePort();
        vGetRadioError(QStringLiteral("Disconnected"));
    }
}

void systemidentification::vGetRadioError(const QString &strErro)
{
    ui->statusBar->showMessage(strErro, 5000);//Mostra o erro durante 5 segundos

    if(strErro == QLatin1String("Connected"))
    {
        disconnect(ui->connectRadio, SIGNAL(clicked()), nullptr, nullptr );
        connect(ui->connectRadio, &QPushButton::clicked, this, &systemidentification::vDisconnectRadio);
        ui->connectRadio->setText(QStringLiteral("Disconnect"));
    }
    else if(strErro == QLatin1String("Disconnected"))
    {
        disconnect(ui->connectRadio, SIGNAL(clicked()), nullptr, nullptr );
        connect(ui->connectRadio, &QPushButton::clicked, this, &systemidentification::vConnectRadio );
        ui->connectRadio->setText(QStringLiteral("Connect"));
    }
}

void systemidentification::vGetPacketError(ErrorCode erro)
{
    switch (erro)
    {

    case CHECKSUM_ERROR:
    {
       ui->statusBar->showMessage(QStringLiteral("CHECKSUM ERROR"), 400);
    }break;

    case DELIMITER_NOT_FOUND:
    {
        ui->statusBar->showMessage(QStringLiteral("DELIMITER NOT FOUND ERROR"), 400);
    }break;

    case PACKET_INCOMPLETE:
    {
        ui->statusBar->showMessage(QStringLiteral("PACKET INCOMPLETE ERROR"), 400);
    }break;

    case OTHER_RADIO_PCKT:
    {
        ui->statusBar->showMessage(QStringLiteral("OTHER RADIO PACKET ERROR"), 400);
    }break;

    case SAFETY_THRESHOLD_ERROR:
    {
        ui->statusBar->showMessage(QStringLiteral("SAFETY THRESHOLD ERROR"), 400);
    }break;

    default:
        break;
    }
}

void systemidentification::vRefreshPorts()
{
    ui->serialPortBox->clear();

    for(const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
    {
        QStringList list;
        list << info.portName();
        ui->serialPortBox->addItem(list.first(), list);
    }
}

void systemidentification::vConnectRadio()
{
    ConfiguracaoRadio configRadio;

    configRadio.bConectar = true;
    configRadio.Porta = ui->serialPortBox->currentText();
    configRadio.baudRate = static_cast<QSerialPort::BaudRate>(ui->baudRateBox->itemData(ui->baudRateBox->currentIndex()).toInt());
    configRadio.dataBits = QSerialPort::DataBits::Data8;
    configRadio.flowControl = QSerialPort::FlowControl::NoFlowControl;
    configRadio.parity = QSerialPort::Parity::NoParity;
    configRadio.stopBits = QSerialPort::StopBits::OneStop;
    configRadio.localEchoEnabled = false;

    vConnectSerialPort(configRadio);
}

void systemidentification::vDisconnectRadio()
{
    ConfiguracaoRadio configRadio;

    configRadio.bConectar = false;

    vConnectSerialPort(configRadio);
}

void systemidentification::vGetSerialPortData()
{
    QByteArray PacoteRecebido;
    ErrorCode erro;

    erro = rdRadio->readData(PacoteRecebido);

    if(erro != NOPCKT_ERROR)//Ocorreu um erro no pacote
    {
        PacoteRecebido.clear();

        vGetPacketError(erro);

        return;
    }


    //Atribuicao dos valores dos sensores e nivel de bateria
    Atributos atbAtributoRobo;
    for(int n=0; n < PLAYERS_PER_SIDE; ++n)
    {
        atbAtributoRobo = futbolEnvironment->rbtRoboAliado[n]->atbRetornaRobo();
        atbAtributoRobo.kickSensor = rdRadio->kick_sensor[n];
        atbAtributoRobo.battery = rdRadio->battery_level[n];

        if(atbAtributoRobo.battery > 50 || atbAtributoRobo.battery < 0)
            atbAtributoRobo.battery = 0;

        if(rdRadio->measured_1[n].size() > 0)
        {
            atbAtributoRobo.dOdometriaRoda1.append(rdRadio->measured_1[n].last());
            atbAtributoRobo.dOdometriaRoda2.append(rdRadio->measured_2[n].last());
            atbAtributoRobo.dOdometriaRoda3.append(rdRadio->measured_3[n].last());
            atbAtributoRobo.dOdometriaRoda4.append(rdRadio->measured_4[n].last());
        }

        futbolEnvironment->rbtRoboAliado[n]->vSetaRobo(atbAtributoRobo);
    }


}
