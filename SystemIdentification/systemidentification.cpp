#include "systemidentification.h"
#include "ui_systemidentification.h"

systemidentification::systemidentification(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::systemidentification)
{
    ui->setupUi(this);

    rdRadio                  = new RadioBase;
    futbolEnvironment        = new AmbienteCampo;
    pmFieldImage = nullptr;
    dmField = nullptr;
    etmFPS.start();
    iFPSCounter.clear();

    vConfigureInterface();
}

systemidentification::~systemidentification()
{
    delete ui;
}

void systemidentification::vConfigureInterface()
{
    //Interface
    QPixmap pmLed;
    pmLed.load(":Images/Leds/circle_blue.svg", "svg");
    pmLed = pmLed.scaled(25,25);
    ui->robotColor->addItem(QIcon(pmLed),"Blue", timeAzul);
    pmLed.load(":Images/Leds/circle_yellow.svg", "svg");
    pmLed = pmLed.scaled(25,25);
    ui->robotColor->addItem(QIcon(pmLed),"Yellow", timeAmarelo);

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(false);
    ui->saveButton->setEnabled(false);

    tmrUpdateInterface = new QTimer(this);
    connect(tmrUpdateInterface, &QTimer::timeout, this, &systemidentification::vUpdateInterface);

    connect(ui->robotColor, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &systemidentification::vRobotColorChanged);
    //Interface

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

void systemidentification::vUpdateInterface()
{
//    if((ui->le_ConfigGerais_FPS->text().toFloat() > dFPS || ui->le_ConfigGerais_FPS->text().toFloat() < dFPS) && ui->le_ConfigGerais_FPS->text().toFloat() > 0)
//        dFPS = ui->le_ConfigGerais_FPS->text().toFloat();

//    if(ui->le_ConfigGerais_PacotesSairVisao->text().toInt() != iFramesParaSairDaVisao && ui->le_ConfigGerais_PacotesSairVisao->text().toInt() > 0)
//        iFramesParaSairDaVisao = ui->le_ConfigGerais_PacotesSairVisao->text().toInt();

//    if(iTamanhoBufferBola != ui->le_ConfigGerais_TamanhoBufferBola->text().toInt())
//    {
//        iTamanhoBufferBola = ui->le_ConfigGerais_TamanhoBufferBola->text().toInt();
//        futbolEnvironment->vtBufferPosBolaVisao.clear();
//    }

//    if(iTamanhoTracoRobo != ui->le_ConfigGerais_TamanhoTraco->text().toInt())
//    {
//        vt2dTracoRobo.clear();
//        iTamanhoTracoRobo = ui->le_ConfigGerais_TamanhoTraco->text().toInt();
//    }


    //Campo
    float fEscalaDesenhoX, fEscalaDesenhoY;
    QVector2D tamanhoCampo = futbolEnvironment->vt2dPegaTamanhoCampo(), tamanhoLabel;
    tamanhoLabel = QVector2D(ui->fieldImage->width(), ui->fieldImage->height());
    fEscalaDesenhoX = (tamanhoCampo.x() + iOffsetCampo*2) / tamanhoLabel.x();
    fEscalaDesenhoY = (tamanhoCampo.y() + iOffsetCampo*2) / tamanhoLabel.y();

    if(dmField->vt2dEscalas().distanceToPoint(QVector2D(fEscalaDesenhoX, fEscalaDesenhoY)) > 1)
    {
        delete dmField; dmField = nullptr;
        delete pmFieldImage; pmFieldImage = nullptr;
        pmFieldImage = new QPixmap(tamanhoLabel.x(),tamanhoLabel.y());

        dmField = new drawMap(tamanhoCampo, tamanhoLabel, fEscalaDesenhoX, fEscalaDesenhoY,
                                    futbolEnvironment->iPegaLarguraGol(), futbolEnvironment->iPegaProfundidadeGol(),
                                    futbolEnvironment->iPegaLarguraAreaPenalty(), futbolEnvironment->iPegaProfundidadeAreaPenalty());
    }

    //Desenha os campos
    dmField->vDesenhaAmbiente(futbolEnvironment, *pmFieldImage);


    //Desenha o traço do robô monitorado
    if(iTamanhoTracoRobo > 0)
    {
        dmField->vDesenhaPontos(futbolEnvironment->vtBufferRoboAliadosKALMAN[ui->robotID->value()], *pmFieldImage, Qt::red, 2.5);
    }

    //Desenha a direcao em que os robos estao mirando e caso algum queira chutar o mesmo eh circulado em vermelho
    Atributos atbRobo;
    for(auto &n : futbolEnvironment->rbtRoboAliado)
    {
        atbRobo = n->atbRetornaRobo();
        if(atbRobo.bEmCampo)
        {

            QVector<QVector2D> vt2dAnguloRobo;
            vt2dAnguloRobo.clear();
            vt2dAnguloRobo.append(atbRobo.vt2dPosicaoAtual);
            vt2dAnguloRobo.append(atbRobo.vt2dPosicaoAtual + QVector2D(150*qCos(atbRobo.rotation), 150*qSin(atbRobo.rotation)));

            dmField->vDesenhaLinhas(vt2dAnguloRobo, *pmFieldImage, QColor(255,120,0));//Direcao que o robo esta olhando na cor laranja

        }
    }
    for(auto &n : futbolEnvironment->rbtRoboAdversario)
    {
        atbRobo = n->atbRetornaRobo();
        if(atbRobo.bEmCampo)
        {
            QVector<QVector2D> vt2dAnguloRobo;
            vt2dAnguloRobo.clear();
            vt2dAnguloRobo.append(atbRobo.vt2dPosicaoAtual);
            vt2dAnguloRobo.append(atbRobo.vt2dPosicaoAtual + QVector2D(150*qCos(atbRobo.rotation), 150*qSin(atbRobo.rotation)));

            dmField->vDesenhaLinhas(vt2dAnguloRobo, *pmFieldImage, QColor(255,120,0));//Direcao que o adversario esta olhando
        }
    }

    int FPS = 1/(etmFPS.nsecsElapsed()/1e9);
    iFPSCounter.prepend(FPS);

    FPS = 0;
    if(iFPSCounter.size() > 15)
        iFPSCounter.pop_back();
    for(auto n : iFPSCounter)
        FPS += n;
    FPS = FPS/iFPSCounter.size();
    etmFPS.restart();

    dmField->vMostrarFPS(FPS, *pmFieldImage);
    ui->fieldImage->setPixmap(*pmFieldImage);


}

void systemidentification::vRobotColorChanged(int index)
{
    Time color = static_cast<Time>(ui->robotColor->itemData(index).toInt());
    futbolEnvironment->CorTime = color;
}

void systemidentification::vUpdateField()
{
    const SSL_WrapperPacket _pkgUltimoPacoteRecebido = RoboController.getLastVision();

    if(_pkgUltimoPacoteRecebido.ByteSize() > 0)
    {
        mtTeste.lock();

        //Atualiza as informacoes dos robos e da bola
        //Aqui sera detectado se o robo saiu da visao ou entao, caso ele esteja no campo sera adicionada sua posicao atual
        //no vetor utilizado pelo kalman para calcular sua posicao real, o mesmo vale para a bola.
        if(_pkgUltimoPacoteRecebido.has_detection())
        {
            const SSL_DetectionFrame & frameDeteccao = _pkgUltimoPacoteRecebido.detection();
            Time timeAtual = static_cast<Time>(ui->robotColor->itemData(ui->robotColor->currentIndex()).toInt());

            vDetectRobot(frameDeteccao);

            //Atualiza as informacoes da bola
            if(frameDeteccao.balls_size() > 0)
            {
                int iNumeroBolas = frameDeteccao.balls_size();

                for(int n=0; n < iNumeroBolas; ++n)
                {
                    vUpdateBall(frameDeteccao, n);
                }
            }

            int iNumeroRobosAliados = 0,
                iNumeroRobosAdversarios = 0;

            // Somos o time azul
            if(timeAtual == timeAzul)
            {
                iNumeroRobosAliados = frameDeteccao.robots_blue_size();
                iNumeroRobosAdversarios = frameDeteccao.robots_yellow_size();
            }
            // Somos o time amarelo
            else if(timeAtual == timeAmarelo)
            {
                iNumeroRobosAliados = frameDeteccao.robots_yellow_size();
                iNumeroRobosAdversarios = frameDeteccao.robots_blue_size();
            }

            for(int n=0; n < iNumeroRobosAliados; ++n)
            {
                vUpdateAlly(frameDeteccao, timeAtual, n);
            }

            for(int n=0; n < iNumeroRobosAdversarios; ++n)
            {
                vUpdateOponnent(frameDeteccao, timeAtual, n);
            }

            //Conta quantos robos aliados tem em campo
            int nAux = 0;
            for(int n=0; n < PLAYERS_PER_SIDE; ++n)
            {
                if(futbolEnvironment->rbtRoboAliado[n]->atbRetornaRobo().bEmCampo == true)
                    nAux++;
            }
            futbolEnvironment->vSetaRobosEmCampo(nAux);
        }

        //Recebe os dados de geometria do campo
        if(_pkgUltimoPacoteRecebido.has_geometry())
        {
            const SSL_GeometryData & frameGeometria = _pkgUltimoPacoteRecebido.geometry();
            bool campoMudou = false;
            vUpdateGeometry(frameGeometria, campoMudou);

            if(campoMudou == true)
            {
                QVector2D tamanhoCampo = futbolEnvironment->vt2dPegaTamanhoCampo();

                if(tmrUpdateInterface->isActive() == false)
                    tmrUpdateInterface->start(tempoAtualizacaoInterface);

                //Campo
                QVector2D tamanhoLabel = QVector2D(ui->fieldImage->width(), ui->fieldImage->height());
                float fEscalaDesenhoX = (tamanhoCampo.x() + iOffsetCampo*2) / tamanhoLabel.x(),
                      fEscalaDesenhoY = (tamanhoCampo.y() + iOffsetCampo*2) / tamanhoLabel.y();

                if(pmFieldImage == nullptr)
                {
                    pmFieldImage = new QPixmap(tamanhoLabel.x(), tamanhoLabel.y());
                }
                else
                {
                    delete pmFieldImage;
                    pmFieldImage = new QPixmap(tamanhoLabel.x(), tamanhoLabel.y());
                }

                if(dmField == nullptr)
                {
                    dmField = new drawMap(tamanhoCampo, tamanhoLabel, fEscalaDesenhoX, fEscalaDesenhoY,
                                                 futbolEnvironment->iPegaLarguraGol(), futbolEnvironment->iPegaProfundidadeGol(),
                                                 futbolEnvironment->iPegaLarguraAreaPenalty(), futbolEnvironment->iPegaProfundidadeAreaPenalty());
                }
                else
                {
                    dmField->vMudarDimensoes(tamanhoCampo, tamanhoLabel, fEscalaDesenhoX, fEscalaDesenhoY,
                                                    futbolEnvironment->iPegaLarguraGol(), futbolEnvironment->iPegaProfundidadeGol(),
                                                    futbolEnvironment->iPegaLarguraAreaPenalty(), futbolEnvironment->iPegaProfundidadeAreaPenalty());
                }

                futbolEnvironment->vResetFrameBola();

                for(int n=0; n < PLAYERS_PER_SIDE; ++n)
                {
                    futbolEnvironment->rbtRoboAliado[n]->vResetFrameNumber();
                    futbolEnvironment->rbtRoboAdversario[n]->vResetFrameNumber();
                }

                //Pode inicializar o kalman aqui

                //Pode inicializar o kalman aqui

            }
        }

        // Kalman para os robos
        Atributos atbRoboAliado;
        QVector2D vt2dKalmanRobos;

        for(int i=0;i<PLAYERS_PER_SIDE;i++)
        {

            atbRoboAliado = futbolEnvironment->rbtRoboAliado[i]->atbRetornaRobo();

            if(futbolEnvironment->vtBufferPosRobosAliadosVisao[i].size() > iTamanhoBufferRobo-1 && atbRoboAliado.bEmCampo)
            {
                vt2dKalmanRobos = futbolEnvironment->vtBufferPosRobosAliadosVisao[i].constFirst();//vt2dKALMANRobo(futbolEnvironment->vtBufferPosRobosAliadosVisao[i]);

                futbolEnvironment->rbtRoboAliado[i]->vSetaPosicao(vt2dKalmanRobos);
                atbRoboAliado = futbolEnvironment->rbtRoboAliado[i]->atbRetornaRobo();

                if((atbRoboAliado.vt2dPosicaoAtual.distanceToPoint(atbRoboAliado.vt2dPosicaoAnterior)/1e6) > 8e-3)
                {
                    atbRoboAliado.dVelocidade = (atbRoboAliado.vt2dPosicaoAtual.distanceToPoint(atbRoboAliado.vt2dPosicaoAnterior)/1e6) * dFPS;
                    atbRoboAliado.vt2dVelocidade = (atbRoboAliado.vt2dPosicaoAtual - atbRoboAliado.vt2dPosicaoAnterior)*1e-3f*dFPS;
                }
                else
                {
                    atbRoboAliado.vt2dVelocidade = QVector2D(0,0);
                }

                futbolEnvironment->rbtRoboAliado[i]->vSetaRobo(atbRoboAliado);
            }

            futbolEnvironment->vtBufferRoboAliadosKALMAN[i].prepend(vt2dKalmanRobos);

            if(futbolEnvironment->vtBufferRoboAliadosKALMAN[i].size() > iTamanhoBufferRobo)
                futbolEnvironment->vtBufferRoboAliadosKALMAN[i].pop_back();
        }

        for(int i=0;i<PLAYERS_PER_SIDE;i++)
        {

            atbRoboAliado = futbolEnvironment->rbtRoboAdversario[i]->atbRetornaRobo();

            if(futbolEnvironment->vtBufferPosRobosAdversariosVisao[i].size() > iTamanhoBufferRobo-1 && atbRoboAliado.bEmCampo)
            {
                vt2dKalmanRobos = futbolEnvironment->vtBufferPosRobosAdversariosVisao[i].constFirst();//vt2dKALMANRobo(futbolEnvironment->vtBufferPosRobosAdversariosVisao[i]);

                futbolEnvironment->rbtRoboAdversario[i]->vSetaPosicao(vt2dKalmanRobos);
                atbRoboAliado = futbolEnvironment->rbtRoboAdversario[i]->atbRetornaRobo();

                if((atbRoboAliado.vt2dPosicaoAtual.distanceToPoint(atbRoboAliado.vt2dPosicaoAnterior)/1e6) > 8e-3)
                {
                    atbRoboAliado.dVelocidade = (atbRoboAliado.vt2dPosicaoAtual.distanceToPoint(atbRoboAliado.vt2dPosicaoAnterior)/1e6) * dFPS;
                    atbRoboAliado.vt2dVelocidade = (atbRoboAliado.vt2dPosicaoAtual - atbRoboAliado.vt2dPosicaoAnterior)*1e-3f*dFPS;
                }
                else
                {
                    atbRoboAliado.vt2dVelocidade = QVector2D(0,0);
                }

                futbolEnvironment->rbtRoboAdversario[i]->vSetaRobo(atbRoboAliado);
            }

            futbolEnvironment->vtBufferRoboAdversariosKALMAN[i].prepend(vt2dKalmanRobos);

            if(futbolEnvironment->vtBufferRoboAdversariosKALMAN[i].size() > iTamanhoBufferRobo)
                futbolEnvironment->vtBufferRoboAdversariosKALMAN[i].pop_back();
        }

        // Kalman para bola
        QVector2D vt2dKalmanBola;

        //Atualiza a posicao da bola com o filtro de kalman
        if(futbolEnvironment->vtBufferPosBolaVisao.size() >= iTamanhoBufferBola)
        {
            vt2dKalmanBola = futbolEnvironment->vtBufferPosBolaVisao.constFirst();//vt2dKalmanBola = vt2dKALMANBola(futbolEnvironment->vtBufferPosBolaVisao);
            //            qDebug()<<"Kalman Bola 1 : "<<vt2dKalmanBola<<"   Kalman Bola 2 : "<<vt2dKALMANBola2(blbola.vt2dPosicaoAtual,blbola.vt2dPosicaoAnterior) ;//"tempo: " << etmTeste.nsecsElapsed()/1e6;
            futbolEnvironment->vSetaPosicaoBola(vt2dKalmanBola);//Esta funcao ja atribui a posicao atual na anterior e a atual na atual
            futbolEnvironment->vtBufferBolaKALMAN.prepend(vt2dKalmanBola);
            //            qDebug()<<"KALMANFILTER : "<<vt2dKalmanFilter() << "     bola sem filtro : "<<futbolEnvironment->vtBufferPosBola.at(0) <<"       filtrokalman : "<<vt2dKalmanBola;

            float fVelocidadeAuxiliar=0;
            fVelocidadeAuxiliar = ((futbolEnvironment->vt2dPosicaoAtualBola().distanceToPoint(
                                    futbolEnvironment->vt2dPosicaoAnteriorBola())/1e6) * dFPS);
            if(fVelocidadeAuxiliar < 10)//So atualiza a velocida para um aumento menor que 10 m/s
                futbolEnvironment->vSetaVelocidadeBola(fVelocidadeAuxiliar);
        }




        if(futbolEnvironment->vtBufferBolaKALMAN.size() > iTamanhoBufferBola)
            futbolEnvironment->vtBufferBolaKALMAN.pop_back();

        mtTeste.unlock();

    }
}

void systemidentification::vDetectRobot(SSL_DetectionFrame frameDeteccao)
{
    Bola blBola;
    Atributos atbAtributosRobo;

    //Se o objeto esta na mesma camera e ja se passou o numero de frames para sair da visao, consideramos que ele esta fora de campo

    futbolEnvironment->vPegaBola(blBola);

    if(frameDeteccao.camera_id() == blBola.iCameraBola &&
       frameDeteccao.frame_number() > (blBola.iCameraFrame[blBola.iCameraBola] + iFramesParaSairDaVisao))
    {
        blBola.bEmCampo = false;
        futbolEnvironment->vSetaBola(&blBola);
    }

    for(int n=0; n < PLAYERS_PER_SIDE; ++n)
    {
        atbAtributosRobo = futbolEnvironment->rbtRoboAliado[n]->atbRetornaRobo();


        if(frameDeteccao.camera_id() == atbAtributosRobo.iCameraRobo &&
           frameDeteccao.frame_number() > (atbAtributosRobo.iCameraFrame[atbAtributosRobo.iCameraRobo] + iFramesParaSairDaVisao))
        {
            atbAtributosRobo.bEmCampo = false;
            atbAtributosRobo.jogadaAtual = Nenhuma;
            futbolEnvironment->rbtRoboAliado[n]->vSetaRobo(atbAtributosRobo);
            futbolEnvironment->vSetaRobosEmCampo(0);
        }

        atbAtributosRobo = futbolEnvironment->rbtRoboAdversario[n]->atbRetornaRobo();

        if(frameDeteccao.camera_id() == atbAtributosRobo.iCameraRobo &&
           frameDeteccao.frame_number() > (atbAtributosRobo.iCameraFrame[atbAtributosRobo.iCameraRobo] + iFramesParaSairDaVisao))
        {
            atbAtributosRobo.bEmCampo = false;
            futbolEnvironment->rbtRoboAdversario[n]->vSetaRobo(atbAtributosRobo);
        }
    }
}

void systemidentification::vUpdateBall(SSL_DetectionFrame frameDeteccao, int nBola)
{
    const SSL_DetectionBall & bola = frameDeteccao.balls(nBola);
    Bola blBola;
    futbolEnvironment->vPegaBola(blBola);

    //Atualiza se a bola esta no campo e o seu frame number e salva a posicao recebida no vetor que sera usado no kalman
    blBola.bEmCampo = true;

    blBola.iCameraBola = frameDeteccao.camera_id();
    blBola.iCameraFrame[blBola.iCameraBola] = frameDeteccao.frame_number();

    //Buffer da bola
    futbolEnvironment->vtBufferPosBolaVisao.prepend(QVector2D(qCeil(bola.x()), qCeil(bola.y())));
    if(futbolEnvironment->vtBufferPosBolaVisao.size() > iTamanhoBufferBola)
    {
        futbolEnvironment->vtBufferPosBolaVisao.pop_back();
    }

    futbolEnvironment->vSetaBola(&blBola);
}

void systemidentification::vUpdateAlly(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo)
{
    SSL_DetectionRobot roboAliado;
    timeAtual == timeAzul ? roboAliado = frameDeteccao.robots_blue(nRobo) : roboAliado = frameDeteccao.robots_yellow(nRobo);

    Atributos atbAtributosRobo; atbAtributosRobo.id = roboAliado.robot_id();

    if(atbAtributosRobo.id < PLAYERS_PER_SIDE)
    {

        atbAtributosRobo = futbolEnvironment->rbtRoboAliado[atbAtributosRobo.id]->atbRetornaRobo();


        futbolEnvironment->vSetaRobosEmCampo(futbolEnvironment->iPegaRobosEmCampo()+1);
        atbAtributosRobo.rotation = roboAliado.orientation();
        atbAtributosRobo.bEmCampo = true;
        atbAtributosRobo.iCameraRobo = frameDeteccao.camera_id();
        atbAtributosRobo.iCameraFrame[atbAtributosRobo.iCameraRobo] = frameDeteccao.frame_number();

        futbolEnvironment->rbtRoboAliado[atbAtributosRobo.id]->vSetaRobo(atbAtributosRobo);

        //Buffer utilizado no calculo do kalman
        futbolEnvironment->vtBufferPosRobosAliadosVisao[atbAtributosRobo.id].prepend(QVector2D(qCeil(roboAliado.x()), qCeil(roboAliado.y())));

        if(futbolEnvironment->vtBufferPosRobosAliadosVisao[atbAtributosRobo.id].size() > iTamanhoBufferRobo)
            futbolEnvironment->vtBufferPosRobosAliadosVisao[atbAtributosRobo.id].pop_back();

    }
}

void systemidentification::vUpdateOponnent(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo)
{
    SSL_DetectionRobot roboAdversario;
    //Se o nosso time é o azul devemos pegar os robos amarelos e vice-versa
    timeAtual == timeAzul ? roboAdversario = frameDeteccao.robots_yellow(nRobo) : roboAdversario = frameDeteccao.robots_blue(nRobo);

    Atributos atbAtributosRobo; atbAtributosRobo.id = roboAdversario.robot_id();

    if(atbAtributosRobo.id < PLAYERS_PER_SIDE)
    {
        atbAtributosRobo = futbolEnvironment->rbtRoboAdversario[atbAtributosRobo.id]->atbRetornaRobo();


        atbAtributosRobo.rotation = roboAdversario.orientation();
        atbAtributosRobo.bEmCampo = true;
        atbAtributosRobo.iCameraRobo = frameDeteccao.camera_id();
        atbAtributosRobo.iCameraFrame[atbAtributosRobo.iCameraRobo] = frameDeteccao.frame_number();

        futbolEnvironment->rbtRoboAdversario[atbAtributosRobo.id]->vSetaRobo(atbAtributosRobo);

        //Buffer utilizado no calculo do kalman
        futbolEnvironment->vtBufferPosRobosAdversariosVisao[atbAtributosRobo.id].prepend(QVector2D(qCeil(roboAdversario.x()), qCeil(roboAdversario.y())));

        if(futbolEnvironment->vtBufferPosRobosAdversariosVisao[atbAtributosRobo.id].size() > iTamanhoBufferRobo)
            futbolEnvironment->vtBufferPosRobosAdversariosVisao[atbAtributosRobo.id].pop_back();


    }
}

void systemidentification::vUpdateGeometry(SSL_GeometryData frameGeometria, bool &tamanhoCampoMudou)
{
    const SSL_GeometryFieldSize& geometriaCampo = frameGeometria.field();
    const google::protobuf::RepeatedPtrField<SSL_FieldCicularArc>& arcosCampo = geometriaCampo.field_arcs();
    const google::protobuf::RepeatedPtrField<SSL_FieldLineSegment>& retasCampo = geometriaCampo.field_lines();

    SSL_FieldCicularArc circulosCampo[arcosCampo.size()];
    SSL_FieldLineSegment linhasCampo[retasCampo.size()];

    //Recebe os circulos do campo
    for(int n=0; n < arcosCampo.size(); ++n)
    {
        circulosCampo[n] = arcosCampo.Get(n);

        if(circulosCampo[n].name() == "CenterCircle")
            futbolEnvironment->vSetaRaioCirculoCentroCampo(circulosCampo[n].radius());
    }

    //Recebe linhas do campo
    for(int n=0; n < retasCampo.size(); ++n)
    {
        linhasCampo[n] = retasCampo.Get(n);

        //Dimensoes da area do penalty
        if(linhasCampo[n].name() == "LeftPenaltyStretch" || linhasCampo[n].name() == "RightPenaltyStretch")
            futbolEnvironment->vSetaLarguraAreaPenalty( QVector2D(linhasCampo[n].p1().x(), linhasCampo[n].p1().y()).distanceToPoint(
                                                                                 QVector2D(linhasCampo[n].p2().x(), linhasCampo[n].p2().y())) );

        else if(linhasCampo[n].name() == "LeftFieldLeftPenaltyStretch" || linhasCampo[n].name() == "LeftFieldRightPenaltyStretch" ||
                linhasCampo[n].name() == "RightFieldRightPenaltyStretch" || linhasCampo[n].name() == "RightFieldLeftPenaltyStretch" )
            futbolEnvironment->vSetaProfundidadeAreaPenalty( QVector2D(linhasCampo[n].p1().x(), linhasCampo[n].p1().y()).distanceToPoint(
                                                                                 QVector2D(linhasCampo[n].p2().x(), linhasCampo[n].p2().y())) );
    }

    //Dimensoes do gol
    futbolEnvironment->vSetaLarguraGol(geometriaCampo.goal_width());
    futbolEnvironment->vSetaProfundidadeGol(geometriaCampo.goal_depth());

    if(futbolEnvironment->vt2dPegaTamanhoCampo() != QVector2D(geometriaCampo.field_length(), geometriaCampo.field_width()))
    {
        tamanhoCampoMudou = true;
        futbolEnvironment->vSetaTamanhoCampo(QVector2D(geometriaCampo.field_length(), geometriaCampo.field_width()));
    }
    //Atualiza o tamanho do campo

    //Assim que chega o pacote de geometria habilita os botoes de comecar jogo e comecar teste
    if(!ui->startButton->isEnabled())
        ui->startButton->setEnabled(true);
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
    while(udpSSLVision->hasPendingDatagrams())
    {
        QByteArray datagram;
        datagram.resize(udpSSLVision->pendingDatagramSize());
        datagram.fill(0, udpSSLVision->pendingDatagramSize());
        udpSSLVision->readDatagram(datagram.data(), datagram.size());

        SSL_WrapperPacket sslvision;
        sslvision.ParseFromArray(datagram, datagram.size());

        RoboController.addVision(sslvision);

        vUpdateField();
    }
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
