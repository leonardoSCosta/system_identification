#include "systemidentification.h"
#include "ui_systemidentification.h"

systemidentification::systemidentification(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::systemidentification)
{
    ui->setupUi(this);

    rdRadio                  = new RadioBase;
    futbolEnvironment        = new AmbienteCampo;
    pmImagemCampo = nullptr;
    dmCampo = nullptr;
    etmFPS.start();
    iFPSCounter.clear();

    contadorLedInterface = 0;
    indiceLed = 0;
    strImagens.append(":Images/Leds/square_green.svg");
    strImagens.append(":Images/Leds/square_grey.svg");

    grsimSimulador = nullptr;

    prbsGenX = new PRBSGenerator();
    prbsGenY = new PRBSGenerator();
    prbsGenW = new PRBSGenerator();

    tmrTimerPRBS = new QTimer(this);
    connect(tmrTimerPRBS, &QTimer::timeout, this, &systemidentification::vGetPRBSValue);

    tmrTimerStep = new QTimer(this);
    connect(tmrTimerStep, &QTimer::timeout, this, &systemidentification::vGetStepValue);

    tmrAtualizaRobo = new QTimer(this);
    connect(tmrAtualizaRobo, &QTimer::timeout, this, &systemidentification::vAtualizaRobo);

    tmrAmostragem = new QTimer(this);
    connect(tmrAmostragem, &QTimer::timeout, this, &systemidentification::vAmostrar);

    dCurrentOutputX = dCurrentOutputY = dCurrentOutputW = 0;
    outCurrentOutput = None;

    serieVx = new QVector<QLineSeries*>;
    serieVy = new QVector<QLineSeries*>;
    serieVw = new QVector<QLineSeries*>;

//    fileVx.close();
//    fileVy.close();
//    fileVw.close();
//    filePx.close();
//    filePy.close();
//    filePw.close();
    fileX.close();
    fileY.close();
    fileW.close();
    dadosX = dadosY = dadosW = "";
//    dadosVw = dadosVy = dadosVx = dadosPx = dadosPy = dadosPw = "";

    vConfiguraInterface();
}

systemidentification::~systemidentification()
{
    if(pmImagemCampo != nullptr)
    {
        delete pmImagemCampo;
    }
    if(grsimSimulador != nullptr)
    {
        delete grsimSimulador;
    }
    delete futbolEnvironment;
    delete serieVx;
    delete serieVy;
    delete serieVw;
    delete prbsGenX;
    delete prbsGenY;
    delete prbsGenW;
    delete ui;
}

void systemidentification::vConfiguraInterface()
{
    //Interface
    QPixmap pmLed;
    pmLed.load(":Images/Leds/circle_blue.svg", "svg");
    pmLed = pmLed.scaled(25,25);
    ui->robotColor->addItem(QIcon(pmLed),"Blue", timeAzul);
    pmLed.load(":Images/Leds/circle_yellow.svg", "svg");
    pmLed = pmLed.scaled(25,25);
    ui->robotColor->addItem(QIcon(pmLed),"Yellow", timeAmarelo);
    pmLed.load(":Images/Leds/square_red.svg", "svg");
    pmLed = pmLed.scaled(25,25);
    ui->labelStatusImage->setPixmap(pmLed);

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(false);
    ui->saveButton->setEnabled(false);

    tmrUpdateInterface = new QTimer(this);
    connect(tmrUpdateInterface, &QTimer::timeout, this, &systemidentification::vAtualizaInterface);

    connect(ui->robotColor, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, &systemidentification::vCorRoboMudou);
    //Interface

    //Network
    connect(ui->connectVision, &QPushButton::clicked, this, &systemidentification::vConectarRede);
    QList<QNetworkInterface> ifInterfaceLocal = QNetworkInterface::allInterfaces();
    for(auto & i : ifInterfaceLocal)
    {
        ui->networkInterfaceBox->addItem(i.humanReadableName());
    }
    //Network

    //Radio
    ui->sslrobocupPacket->setEnabled(false);
    connect(ui->connectRadio, &QPushButton::clicked, this, &systemidentification::vConectarRadio);
    connect(ui->refreshPort, &QPushButton::clicked, this, &systemidentification::vAtualizaPortas);
    connect(rdRadio->serial, &QSerialPort::readyRead, this, &systemidentification::vRecebeDadosSerialPort);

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

    //Graficos
    QChart::ChartTheme tema = QChart::ChartTheme::ChartThemeDark;
    chartViewVx = new QChartView(chartConfiguraGrafico("Vx", "(m/s)", serieVx));
    chartViewVx->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    chartViewVx->setMaximumSize(550,300);
    chartViewVx->setMinimumSize(100,100);
    chartViewVx->chart()->setMargins(QMargins(5,5,5,5));
    chartViewVx->chart()->setTheme(tema);

    chartViewVy = new QChartView(chartConfiguraGrafico("Vy", "(m/s)", serieVy));
    chartViewVy->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    chartViewVy->setMaximumSize(550,300);
    chartViewVy->setMinimumSize(100,100);
    chartViewVy->chart()->setMargins(QMargins(5,5,5,5));
    chartViewVy->chart()->setTheme(tema);

    chartViewVw = new QChartView(chartConfiguraGrafico("Vw", "(rad/s)", serieVw));
    chartViewVw->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    chartViewVw->setMaximumSize(550,300);
    chartViewVw->setMinimumSize(100,100);
    chartViewVw->chart()->setMargins(QMargins(5,5,5,5));
    chartViewVw->chart()->setTheme(tema);

    ui->layoutGraphs->addWidget(chartViewVx);
    ui->layoutGraphs->addWidget(chartViewVy);
    ui->layoutGraphs->addWidget(chartViewVw);

    chartViewVx->setRenderHint(QPainter::Antialiasing, false);
    chartViewVy->setRenderHint(QPainter::Antialiasing, false);
    chartViewVw->setRenderHint(QPainter::Antialiasing, false);
    //Graficos
}

void systemidentification::vAtualizaInterface()
{
    //Campo
    float fEscalaDesenhoX, fEscalaDesenhoY;
    QVector2D tamanhoCampo = futbolEnvironment->vt2dPegaTamanhoCampo(), tamanhoLabel;
    tamanhoLabel = QVector2D(ui->fieldImage->width(), ui->fieldImage->height());
    fEscalaDesenhoX = (tamanhoCampo.x() + iOffsetCampo*2) / tamanhoLabel.x();
    fEscalaDesenhoY = (tamanhoCampo.y() + iOffsetCampo*2) / tamanhoLabel.y();

    if(dmCampo->vt2dEscalas().distanceToPoint(QVector2D(fEscalaDesenhoX, fEscalaDesenhoY)) > 1)
    {
        delete dmCampo; dmCampo = nullptr;
        delete pmImagemCampo; pmImagemCampo = nullptr;
        pmImagemCampo = new QPixmap(tamanhoLabel.x(),tamanhoLabel.y());

        dmCampo = new drawMap(tamanhoCampo, tamanhoLabel, fEscalaDesenhoX, fEscalaDesenhoY,
                                    futbolEnvironment->iPegaLarguraGol(), futbolEnvironment->iPegaProfundidadeGol(),
                                    futbolEnvironment->iPegaLarguraAreaPenalty(), futbolEnvironment->iPegaProfundidadeAreaPenalty());
    }

    //Desenha os campos
    dmCampo->vDesenhaAmbiente(futbolEnvironment, *pmImagemCampo);


    //Desenha o traço do robô monitorado
    if(iTamanhoTracoRobo > 0)
    {
        dmCampo->vDesenhaPontos(futbolEnvironment->vtBufferRoboAliadosKALMAN[ui->robotID->value()], *pmImagemCampo, Qt::red, 2.5);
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

            dmCampo->vDesenhaLinhas(vt2dAnguloRobo, *pmImagemCampo, QColor(255,120,0));//Direcao que o robo esta olhando na cor laranja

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

            dmCampo->vDesenhaLinhas(vt2dAnguloRobo, *pmImagemCampo, QColor(255,120,0));//Direcao que o adversario esta olhando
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

    dmCampo->vMostrarFPS(FPS, *pmImagemCampo);
    ui->fieldImage->setPixmap(*pmImagemCampo);

    contadorLedInterface++;

    if(contadorLedInterface == 15 && outCurrentOutput != None)
    {
        contadorLedInterface = 0;
        QPixmap pmLed;
        pmLed.load(strImagens.at(indiceLed), "svg");
        pmLed = pmLed.scaled(25,25);
        ui->labelStatusImage->setPixmap(pmLed);
        indiceLed++;
        if(indiceLed > 1)
            indiceLed = 0;
    }

    vAtualizaGraficos();
}

void systemidentification::vCorRoboMudou(int index)
{
    Time color = static_cast<Time>(ui->robotColor->itemData(index).toInt());
    futbolEnvironment->CorTime = color;
}

void systemidentification::vAtualizaCampo()
{
    const SSL_WrapperPacket _pkgUltimoPacoteRecebido = RoboController.getLastVision();

    if(_pkgUltimoPacoteRecebido.ByteSize() > 0)
    {
        //Atualiza as informacoes dos robos e da bola
        //Aqui sera detectado se o robo saiu da visao ou entao, caso ele esteja no campo sera adicionada sua posicao atual
        //no vetor utilizado pelo kalman para calcular sua posicao real, o mesmo vale para a bola.
        if(_pkgUltimoPacoteRecebido.has_detection())
        {
            const SSL_DetectionFrame & frameDeteccao = _pkgUltimoPacoteRecebido.detection();
            Time timeAtual = static_cast<Time>(ui->robotColor->itemData(ui->robotColor->currentIndex()).toInt());

            vDetectaRobo(frameDeteccao);

            //Atualiza as informacoes da bola
            if(frameDeteccao.balls_size() > 0)
            {
                int iNumeroBolas = frameDeteccao.balls_size();

                for(int n=0; n < iNumeroBolas; ++n)
                {
                    vAtualizaBola(frameDeteccao, n);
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
                vAtualizaAliado(frameDeteccao, timeAtual, n);
            }

            for(int n=0; n < iNumeroRobosAdversarios; ++n)
            {
                vAtualizaOponente(frameDeteccao, timeAtual, n);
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
            vAtualizaGeometria(frameGeometria, campoMudou);

            if(campoMudou == true)
            {
                QVector2D tamanhoCampo = futbolEnvironment->vt2dPegaTamanhoCampo();

                if(tmrUpdateInterface->isActive() == false)
                    tmrUpdateInterface->start(tempoAtualizacaoInterface);

                //Campo
                QVector2D tamanhoLabel = QVector2D(ui->fieldImage->width(), ui->fieldImage->height());
                float fEscalaDesenhoX = (tamanhoCampo.x() + iOffsetCampo*2) / tamanhoLabel.x(),
                      fEscalaDesenhoY = (tamanhoCampo.y() + iOffsetCampo*2) / tamanhoLabel.y();

                if(pmImagemCampo == nullptr)
                {
                    pmImagemCampo = new QPixmap(tamanhoLabel.x(), tamanhoLabel.y());
                }
                else
                {
                    delete pmImagemCampo;
                    pmImagemCampo = new QPixmap(tamanhoLabel.x(), tamanhoLabel.y());
                }

                if(dmCampo == nullptr)
                {
                    dmCampo = new drawMap(tamanhoCampo, tamanhoLabel, fEscalaDesenhoX, fEscalaDesenhoY,
                                                 futbolEnvironment->iPegaLarguraGol(), futbolEnvironment->iPegaProfundidadeGol(),
                                                 futbolEnvironment->iPegaLarguraAreaPenalty(), futbolEnvironment->iPegaProfundidadeAreaPenalty());
                }
                else
                {
                    dmCampo->vMudarDimensoes(tamanhoCampo, tamanhoLabel, fEscalaDesenhoX, fEscalaDesenhoY,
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
            if(futbolEnvironment->vtBufferPosRobosAliadosVisao[i].size() >= iTamanhoBufferRobo && atbRoboAliado.bEmCampo)
            {
                vt2dKalmanRobos = futbolEnvironment->vtBufferPosRobosAliadosVisao[i].constFirst();//vt2dKALMANRobo(futbolEnvironment->vtBufferPosRobosAliadosVisao[i]);

                if(vt2dKalmanRobos.distanceToPoint(atbRoboAliado.vt2dPosicaoAtual) > 1)
                {
                    futbolEnvironment->rbtRoboAliado[i]->vSetaPosicao(vt2dKalmanRobos);
                    atbRoboAliado = futbolEnvironment->rbtRoboAliado[i]->atbRetornaRobo();
                }

                float dist = 0;
                for(int n=0; n < iTamanhoBufferRobo-1; ++n)
                {
                    dist += futbolEnvironment->vtBufferPosRobosAliadosVisao[i].at(n).distanceToPoint(futbolEnvironment->vtBufferPosRobosAliadosVisao[i].at(n+1));
                }
                dist = (dist/((iTamanhoBufferRobo-1)*1e3))/(1/dFPS);

//                if(qAbs(dist - atbRoboAliado.dVelocidade) > 0.1)
//                {
                    atbRoboAliado.dVelocidade = dist;//(clsAuxiliar::fCalculaDistancia(atbRobo.vt2dPosicaoAtual*1e-3, atbRobo.vt2dPosicaoAnterior*1e-3)) * (1/dDeltaTKalman);

                    atbRoboAliado.vt2dVelocidade = (atbRoboAliado.vt2dPosicaoAtual - atbRoboAliado.vt2dPosicaoAnterior);/*(atbRoboAliado.vt2dPosicaoAtual - atbRoboAliado.vt2dPosicaoAnterior)*1e-3f*dFPS;*/
                    atbRoboAliado.vt2dVelocidade.normalize();
                    atbRoboAliado.vt2dVelocidade *= atbRoboAliado.dVelocidade;
                    atbRoboAliado.vt2dVelocidade = decompoeVelocidadeRobo(atbRoboAliado.vt2dVelocidade, atbRoboAliado);
//                }

                futbolEnvironment->rbtRoboAliado[i]->vSetaRobo(atbRoboAliado);
            }

            futbolEnvironment->vtBufferRoboAliadosKALMAN[i].prepend(vt2dKalmanRobos);

            if(futbolEnvironment->vtBufferRoboAliadosKALMAN[i].size() > iTamanhoBufferRobo)
                futbolEnvironment->vtBufferRoboAliadosKALMAN[i].pop_back();
        }

        for(int i=0;i<PLAYERS_PER_SIDE;i++)
        {

            atbRoboAliado = futbolEnvironment->rbtRoboAdversario[i]->atbRetornaRobo();

            if(futbolEnvironment->vtBufferPosRobosAdversariosVisao[i].size() >= iTamanhoBufferRobo && atbRoboAliado.bEmCampo)
            {
                vt2dKalmanRobos = futbolEnvironment->vtBufferPosRobosAdversariosVisao[i].constFirst();//vt2dKALMANRobo(futbolEnvironment->vtBufferPosRobosAdversariosVisao[i]);

                futbolEnvironment->rbtRoboAdversario[i]->vSetaPosicao(vt2dKalmanRobos);
                atbRoboAliado = futbolEnvironment->rbtRoboAdversario[i]->atbRetornaRobo();

                if((atbRoboAliado.vt2dPosicaoAtual.distanceToPoint(atbRoboAliado.vt2dPosicaoAnterior)) > 1)
                {
                    atbRoboAliado.dVelocidade = (atbRoboAliado.vt2dPosicaoAtual.distanceToPoint(atbRoboAliado.vt2dPosicaoAnterior)/1e3) * dFPS;
                    atbRoboAliado.vt2dVelocidade = (atbRoboAliado.vt2dPosicaoAtual - atbRoboAliado.vt2dPosicaoAnterior)*1e-3f*dFPS;
                    atbRoboAliado.vt2dVelocidade = decompoeVelocidadeRobo(atbRoboAliado.vt2dVelocidade, atbRoboAliado);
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
            futbolEnvironment->vSetaPosicaoBola(vt2dKalmanBola);//Esta funcao ja atribui a posicao atual na anterior e a atual na atual
            futbolEnvironment->vtBufferBolaKALMAN.prepend(vt2dKalmanBola);

            float fVelocidadeAuxiliar=0;
            fVelocidadeAuxiliar = ((futbolEnvironment->vt2dPosicaoAtualBola().distanceToPoint(
                                    futbolEnvironment->vt2dPosicaoAnteriorBola())/1e6) * dFPS);
            if(fVelocidadeAuxiliar < 10)//So atualiza a velocida para um aumento menor que 10 m/s
                futbolEnvironment->vSetaVelocidadeBola(fVelocidadeAuxiliar);
        }




        if(futbolEnvironment->vtBufferBolaKALMAN.size() > iTamanhoBufferBola)
            futbolEnvironment->vtBufferBolaKALMAN.pop_back();
    }
}

void systemidentification::vDetectaRobo(SSL_DetectionFrame frameDeteccao)
{
    Bola blBola;
    Atributos atbAtributosRobo;

    //Se o objeto esta na mesma camera e ja se passou o numero de frames para sair da visao, consideramos que ele esta fora de campo

    futbolEnvironment->vPegaBola(blBola);

    if(frameDeteccao.frame_number() > (blBola.iCameraFrame[blBola.iCameraBola] + iFramesParaSairDaVisao))
    {
        blBola.bEmCampo = false;
        futbolEnvironment->vSetaBola(&blBola);
    }

    for(int n=0; n < PLAYERS_PER_SIDE; ++n)
    {
        atbAtributosRobo = futbolEnvironment->rbtRoboAliado[n]->atbRetornaRobo();


        if(frameDeteccao.frame_number() > (atbAtributosRobo.iCameraFrame[atbAtributosRobo.iCameraRobo] + iFramesParaSairDaVisao))
        {
            atbAtributosRobo.bEmCampo = false;
            atbAtributosRobo.jogadaAtual = Nenhuma;
            futbolEnvironment->rbtRoboAliado[n]->vSetaRobo(atbAtributosRobo);
            futbolEnvironment->vSetaRobosEmCampo(0);
        }

        atbAtributosRobo = futbolEnvironment->rbtRoboAdversario[n]->atbRetornaRobo();

        if(frameDeteccao.frame_number() > (atbAtributosRobo.iCameraFrame[atbAtributosRobo.iCameraRobo] + iFramesParaSairDaVisao))
        {
            atbAtributosRobo.bEmCampo = false;
            futbolEnvironment->rbtRoboAdversario[n]->vSetaRobo(atbAtributosRobo);
        }
    }
}

void systemidentification::vAtualizaBola(SSL_DetectionFrame frameDeteccao, int nBola)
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

void systemidentification::vAtualizaAliado(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo)
{
    SSL_DetectionRobot roboAliado;
    timeAtual == timeAzul ? roboAliado = frameDeteccao.robots_blue(nRobo) : roboAliado = frameDeteccao.robots_yellow(nRobo);

    Atributos atbAtributosRobo; atbAtributosRobo.id = roboAliado.robot_id();

    if(atbAtributosRobo.id < PLAYERS_PER_SIDE)
    {

        atbAtributosRobo = futbolEnvironment->rbtRoboAliado[atbAtributosRobo.id]->atbRetornaRobo();


        futbolEnvironment->vSetaRobosEmCampo(futbolEnvironment->iPegaRobosEmCampo()+1);
        atbAtributosRobo.dVelocidadeAngular = (roboAliado.orientation() - atbAtributosRobo.rotation)*dFPS;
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

void systemidentification::vAtualizaOponente(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo)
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

        //futbolEnvironment->rbtRoboAdversario[atbAtributosRobo.id]->vSetaRobo(atbAtributosRobo);

        //Buffer utilizado no calculo do kalman
        futbolEnvironment->vtBufferPosRobosAdversariosVisao[atbAtributosRobo.id].prepend(QVector2D(qCeil(roboAdversario.x()), qCeil(roboAdversario.y())));

        if(futbolEnvironment->vtBufferPosRobosAdversariosVisao[atbAtributosRobo.id].size() > iTamanhoBufferRobo)
            futbolEnvironment->vtBufferPosRobosAdversariosVisao[atbAtributosRobo.id].pop_back();


    }
}

void systemidentification::vAtualizaGeometria(SSL_GeometryData frameGeometria, bool &tamanhoCampoMudou)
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

void systemidentification::vConectarRede()
{
    ui->connectVision->setText(QStringLiteral("Disconnect"));

    QList<QNetworkInterface> ifInterfaceLocal = QNetworkInterface::allInterfaces();

    QHostAddress haEnderecoGrupoVisao(ui->visionIP->text());
    udpSSLVision = new QUdpSocket(this);
    udpSSLVision->bind(QHostAddress::AnyIPv4, ui->visionPort->text().toInt(), QUdpSocket::ShareAddress);
    udpSSLVision->setMulticastInterface(ifInterfaceLocal.at(ui->networkInterfaceBox->currentIndex()));
    udpSSLVision->joinMulticastGroup(haEnderecoGrupoVisao);

    connect(udpSSLVision, &QUdpSocket::readyRead, this, &systemidentification::vProcessaVisao);

    ui->connectVision->disconnect(SIGNAL(clicked()));
    connect(ui->connectVision, &QPushButton::clicked, this, &systemidentification::vDesconectarRede);

    udpGrsim = new QUdpSocket(this);
    udpGrsim->bind(QHostAddress::AnyIPv4, 20011, QUdpSocket::ShareAddress);
    udpGrsim->setMulticastInterface(ifInterfaceLocal.at(ui->networkInterfaceBox->currentIndex()));
    udpGrsim->joinMulticastGroup(QHostAddress("127.0.0.1"));

    if(grsimSimulador == nullptr)
        grsimSimulador = new RoboFei_Simulator(udpGrsim, QHostAddress("127.0.0.1"), 20011);

    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(true);
}

void systemidentification::vDesconectarRede()
{
    ui->connectVision->setText("Connect");

    udpSSLVision->disconnect(SIGNAL(readyRead() ) );
    udpSSLVision->close();

    udpGrsim->close();

    ui->connectVision->disconnect(SIGNAL(clicked()));
    connect(ui->connectVision, &QPushButton::clicked, this, &systemidentification::vConectarRede);

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(false);
}

void systemidentification::vProcessaVisao()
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

        vAtualizaCampo();
    }
}

void systemidentification::vConectarSerialPort(const ConfiguracaoRadio &ConfiguracoesRadio)
{
    rdRadio->setConfig(&ConfiguracoesRadio);

    if(ConfiguracoesRadio.bConectar == true)
    {
        bool bRadioConectado = rdRadio->configureSerialPort();

        if(bRadioConectado == false)
            vTrataErroRadio(rdRadio->serial->errorString());
        else
        {
            vTrataErroRadio(QStringLiteral("Connected"));
        }
    }
    else
    {
        rdRadio->closePort();
        vTrataErroRadio(QStringLiteral("Disconnected"));
    }
}

void systemidentification::vTrataErroRadio(const QString &strErro)
{
    ui->statusBar->showMessage(strErro, 5000);//Mostra o erro durante 5 segundos

    if(strErro == QLatin1String("Connected"))
    {
        disconnect(ui->connectRadio, SIGNAL(clicked()), nullptr, nullptr );
        connect(ui->connectRadio, &QPushButton::clicked, this, &systemidentification::vDesconectarRadio);
        ui->connectRadio->setText(QStringLiteral("Disconnect"));
    }
    else if(strErro == QLatin1String("Disconnected"))
    {
        disconnect(ui->connectRadio, SIGNAL(clicked()), nullptr, nullptr );
        connect(ui->connectRadio, &QPushButton::clicked, this, &systemidentification::vConectarRadio );
        ui->connectRadio->setText(QStringLiteral("Connect"));
    }
}

void systemidentification::vTrataErroPacote(ErrorCode erro)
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

void systemidentification::vAtualizaPortas()
{
    ui->serialPortBox->clear();

    for(const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
    {
        QStringList list;
        list << info.portName();
        ui->serialPortBox->addItem(list.first(), list);
    }
}

void systemidentification::vConectarRadio()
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

    vConectarSerialPort(configRadio);
}

void systemidentification::vDesconectarRadio()
{
    ConfiguracaoRadio configRadio;

    configRadio.bConectar = false;

    vConectarSerialPort(configRadio);
}

void systemidentification::vRecebeDadosSerialPort()
{
    QByteArray PacoteRecebido;
    ErrorCode erro;

    erro = rdRadio->readData(PacoteRecebido);

    if(erro != NOPCKT_ERROR)//Ocorreu um erro no pacote
    {
        PacoteRecebido.clear();

        vTrataErroPacote(erro);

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

QChart *systemidentification::chartConfiguraGrafico(QString _velocidade, QString _unidade, QVector<QLineSeries *> *serie)
{
    //![1]
    QChart *chart = new QChart();
    //chart->setTitle("Teste");
    chart->legend()->setVisible(true);
    //![1]

    //![2]
    serie->append(new QLineSeries(chart));
    serie->at(0)->setName(_velocidade + " - Sent");
    serie->at(0)->append(0,0);
    serie->at(0)->append(10,10);
    chart->addSeries(serie->at(0));

    serie->append(new QLineSeries(chart));
    serie->at(1)->setName(_velocidade + " - Measured");
    serie->at(1)->append(2,2);
    serie->at(1)->append(8,8);
    chart->addSeries(serie->at(1));
    //![2]

    //![3]
    chart->createDefaultAxes();
    chart->axes(Qt::Horizontal).first()->setRange(0, 25.5);
    chart->axes(Qt::Horizontal).first()->setTitleText("t (s)");
    chart->axes(Qt::Vertical).first()->setRange(-3, 3);
    chart->axes(Qt::Vertical).first()->setTitleText("v "+_unidade);

    //![3]
    //!
    //![4]
    // Add space to label to add space between labels and axis
    QValueAxis *axisY = qobject_cast<QValueAxis*>(chart->axes(Qt::Vertical).first());
    Q_ASSERT(axisY);
    axisY->setLabelFormat("%.1f  ");
    //![4]

    return chart;
}

void systemidentification::vAtualizaGraficos()
{
    QVector3D velRobo = futbolEnvironment->rbtRoboAliado[ui->robotID->value()]->vt3dPegaVelocidadeRobo();

    if(ui->signalPRBS->isChecked() && tmrAmostragem->isActive())
    {
        float tempo = tempoReal.nsecsElapsed()/1e9;
//        if(outCurrentOutput == X)
//        {
            serieVx->at(0)->append(tempo, dCurrentOutputX);
            serieVx->at(1)->append(tempo, velRobo.x());
//        }
//        else if(outCurrentOutput == Y)
//        {
            serieVy->at(0)->append(tempo, dCurrentOutputY);
            serieVy->at(1)->append(tempo, velRobo.y());
//        }
//        else if(outCurrentOutput == W)
//        {
            serieVw->at(0)->append(tempo, dCurrentOutputW);
            serieVw->at(1)->append(tempo, velRobo.z());
//        }
    }
    else if(ui->signalStep->isChecked() && tmrAmostragem->isActive())
    {
        if(outCurrentOutput == X)
        {
            serieVx->at(0)->append(fTStep, dCurrentOutputX);
            serieVx->at(1)->append(fTStep, velRobo.x());

            if(velRobo.x()/(0.632*ui->STEPlinearAmplitudeBox->value()) >= 1 && ui->labelTminXValue->text() == "0 ms")
            {
                ui->labelTminXValue->setText( QString::number(fTStep*1e3-ui->STEPriseInstantBox->value()) + " ms");
            }
        }
        else if(outCurrentOutput == Y)
        {
            serieVy->at(0)->append(fTStep, dCurrentOutputY);
            serieVy->at(1)->append(fTStep, velRobo.y());

            if(velRobo.y()/(0.632*ui->STEPlinearAmplitudeBox->value()) >= 1 && ui->labelTminYValue->text() == "0 ms")
            {
                ui->labelTminYValue->setText( QString::number(fTStep*1e3-ui->STEPriseInstantBox->value()) + " ms");
            }
        }
        else if(outCurrentOutput == W)
        {
            serieVw->at(0)->append(fTStep, dCurrentOutputW);
            serieVw->at(1)->append(fTStep, velRobo.z());

            if(velRobo.z()/(0.632*ui->STEPangularAmplitudeBox->value()) >= 1 && ui->labelTminWValue->text() == "0 ms")
            {
                ui->labelTminWValue->setText( QString::number(fTStep*1e3-ui->STEPriseInstantBox->value()) + " ms");
            }
        }
    }
}

void systemidentification::vSalvar()
{
    tmrAmostragem->stop();
    QMessageBox msgBox;
    msgBox.setText("Finished data acquisition.");
    msgBox.setInformativeText("Would you like to save?");
    msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Save);

    switch (msgBox.exec())
    {
      case QMessageBox::Save:
          on_saveButton_clicked();
          break;
      case QMessageBox::Cancel:
          break;
      default:
          // should never be reached
          break;
    }
}

void systemidentification::vAbrirArquivos(QString fileName, QFile &file)
{
    if(!file.isOpen())
    {
        if(fileName != "")
        {
            file.setFileName(fileName);
            file.open(QIODevice::ReadOnly | QIODevice::Text | QIODevice::ReadWrite);
        }
    }
}

void systemidentification::vSalvarDados(QString dados, QFile &file)
{
    if(file.isOpen())
    {
        file.flush();

        QTextStream stream(&file);

        stream << dados;
        file.close();
    }
}

void systemidentification::on_startButton_clicked()
{
    ui->saveButton->setEnabled(false);
//    dadosVx = dadosVy = "Time (s);Vsent (m/s);Vmeasured (m/s)\n";
//    dadosVw = "Time (s);Vsent (rad/s);Vmeasured (rad/s)\n";
//    dadosPx = dadosPy = "Time (s);Pos (m)\n";
//    dadosPw = "Time (s);Theta (rad)\n";
    dadosX = dadosY = "Time(s);Vsent(m/s);VMeasured(m/s);PosX(m);PosY(m)\n";
    dadosW = "Time(s);Vsent(rad/s);VMeasured(rad/s);Rotation(rad)\n";

    tmrAmostragem->start(tempoAmostragem);
    tempoReal.restart();

    if(ui->signalPRBS->isChecked())
    {
        ui->pagePRBSParameters->setEnabled(false);

        outCurrentOutput = X;
        contadorLedInterface = 0;

        prbsGenX->startPRBS();
        prbsGenY->startPRBS();
        prbsGenW->startPRBS();

        serieVw->at(0)->clear();
        serieVw->at(1)->clear();
        serieVx->at(0)->clear();
        serieVx->at(1)->clear();
        serieVy->at(0)->clear();
        serieVy->at(1)->clear();

        if(ui->PRBSswitchingTimeBox->value() > 0)
        {
            tmrTimerPRBS->start(ui->PRBSswitchingTimeBox->value());
            tmrAtualizaRobo->start(15);
            ui->labelStatusIdent->setText(ui->labelStatusIdent->text().section(":", 0,0) + ": Running");
        }
        else
            ui->statusBar->showMessage("You must use a switching time greater than 0", 2000);
    }
    else if(ui->signalStep->isChecked())
    {
        ui->pageStepParameter->setEnabled(false);

        outCurrentOutput = X;
        contadorLedInterface = 0;

        serieVw->at(0)->clear();
        serieVw->at(1)->clear();
        serieVx->at(0)->clear();
        serieVx->at(1)->clear();
        serieVy->at(0)->clear();
        serieVy->at(1)->clear();

        ui->labelTminXValue->setText("0 ms");
        ui->labelTminYValue->setText("0 ms");
        ui->labelTminWValue->setText("0 ms");

        fTStep = 0;
        tmrTimerStep->start(tempoAtualizacaoStep);
        tmrAtualizaRobo->start(15);
        ui->labelStatusIdent->setText(ui->labelStatusIdent->text().section(":", 0,0) + ": Running");
    }
}

void systemidentification::vGetPRBSValue()
{
    double linearAmp = ui->PRBSlinearAmplitudeBox->value();
    double angularAmp = ui->PRBSangularAmplitudeBox->value();

    dCurrentOutputX = prbsGenX->dGetValue(linearAmp)  + ui->PRBSbaseValueLinearBox->value();
    dCurrentOutputY = prbsGenY->dGetValue(linearAmp)  + ui->PRBSbaseValueLinearBox->value();
    dCurrentOutputW = prbsGenW->dGetValue(angularAmp) + ui->PRBSbaseValueAngularBox->value();

    if(dCurrentOutputW <= -900 && dCurrentOutputY <= -900 && dCurrentOutputX <= -900)
    {
        outCurrentOutput = None;
        tmrTimerPRBS->stop();
        tmrAtualizaRobo->stop();
        dCurrentOutputX = 0;
        dCurrentOutputY = 0;
        dCurrentOutputW = 0;
        ui->labelStatusIdent->setText(ui->labelStatusIdent->text().section(":", 0,0) + ": Finished");
        ui->pagePRBSParameters->setEnabled(true);
        ui->saveButton->setEnabled(true);

        vSalvar();
    }
}

void systemidentification::vGetStepValue()
{
    double linearAmp = ui->STEPlinearAmplitudeBox->value();
    double angularAmp = ui->STEPangularAmplitudeBox->value();

    fTStep += tempoAtualizacaoStep/1e3;

    switch (outCurrentOutput)
    {
    case X:
    {
        dCurrentOutputX = dGetStepValue(linearAmp);
        dCurrentOutputY = 0;
        dCurrentOutputW = 0;

        if(dCurrentOutputX <= -900)
        {
            outCurrentOutput = Y;
            fTStep = 0;
            tempoReal.restart();
        }
    }break;

    case Y:
    {
        dCurrentOutputX = 0;
        dCurrentOutputY = dGetStepValue(linearAmp);
        dCurrentOutputW = 0;

        if(dCurrentOutputY <= -900)
        {
            outCurrentOutput = W;
            fTStep = 0;
            tempoReal.restart();
        }
    }break;

    case W:
    {
        dCurrentOutputX = 0;
        dCurrentOutputY = 0;
        dCurrentOutputW = dGetStepValue(angularAmp);

        if(dCurrentOutputW <= -900)
        {
            outCurrentOutput = None;
            tmrAtualizaRobo->stop();
            tmrTimerStep->stop();
            dCurrentOutputX = 0;
            dCurrentOutputY = 0;
            dCurrentOutputW = 0;
            ui->labelStatusIdent->setText(ui->labelStatusIdent->text().section(":", 0,0) + ": Finished");
            ui->pageStepParameter->setEnabled(true);
            ui->saveButton->setEnabled(true);
            fTStep = 0;

            vSalvar();
        }
    }break;

    default://None
    {
    }
        break;
    }
}

void systemidentification::on_antialiasingCheck_toggled(bool checked)
{
    chartViewVx->setRenderHint(QPainter::Antialiasing, checked);
    chartViewVy->setRenderHint(QPainter::Antialiasing, checked);
    chartViewVw->setRenderHint(QPainter::Antialiasing, checked);
}

void systemidentification::on_PRBSswitchingTimeBox_valueChanged(int arg1)
{
    chartViewVx->chart()->axes(Qt::Horizontal).first()->setRange(0, 255*arg1/1e3);
    chartViewVy->chart()->axes(Qt::Horizontal).first()->setRange(0, 255*arg1/1e3);
    chartViewVw->chart()->axes(Qt::Horizontal).first()->setRange(0, 255*arg1/1e3);

}

void systemidentification::vAtualizaRobo()
{
    int robo = ui->robotID->value();
    futbolEnvironment->rbtRoboAliado[robo]->vSetaVelocidade(dCurrentOutputX, dCurrentOutputY,
                                                            dCurrentOutputW, 100);
    Atributos atbRobo = futbolEnvironment->rbtRoboAliado[robo]->atbRetornaRobo();
    if(!rdRadio->sendData(atbRobo) )
        ui->statusBar->showMessage("Serial Port disconnected", 500);

    ROBO_SIM simRobo;

    simRobo.velangular = atbRobo.cmd_w;//ret.z();//Gira
    simRobo.velnormal  = -atbRobo.cmd_vx;//ret.y();//Anda pra cima (-x)
    simRobo.veltangent = atbRobo.cmd_vy;//ret.x();//Anda pra frente (y)
    simRobo.id = robo;
    simRobo.wheelsspeed = false;

    grsimSimulador->send_packet(grsimSimulador->create_packet(simRobo,futbolEnvironment->CorTime));
}

void systemidentification::vAmostrar()
{
    QVector3D velRobo = futbolEnvironment->rbtRoboAliado[ui->robotID->value()]->vt3dPegaVelocidadeRobo();
    QVector2D posRobo = futbolEnvironment->rbtRoboAliado[ui->robotID->value()]->vt2dPosicaoAtualRobo();
    float anguloRobo  = futbolEnvironment->rbtRoboAliado[ui->robotID->value()]->atbRetornaRobo().rotation;
    if(anguloRobo < 0)
        anguloRobo = 2*M_PI + anguloRobo;
    float tempo = tempoReal.nsecsElapsed()/1e9;

//    if(outCurrentOutput == X)
//    {
//        dadosVx += QString::number(tempo) + ";" + QString::number(dCurrentOutputX) + ";" + QString::number(velRobo.x()) + "\n";
//        dadosPx += QString::number(tempo) + ";" + QString::number(posRobo.x()/1e3) + "\n";
        dadosX  += QString::number(tempo) + ";" + QString::number(dCurrentOutputX) + ";" + QString::number(velRobo.x()) + ";" +
                   QString::number(posRobo.x()/1e3) + ";" + QString::number(posRobo.y()/1e3) + "\n";
//    }
//    else if(outCurrentOutput == Y)
//    {
//        dadosVy += QString::number(tempo) + ";" + QString::number(dCurrentOutputY) + ";" + QString::number(velRobo.y()) + "\n";
//        dadosPy += QString::number(tempo) + ";" + QString::number(posRobo.y()/1e3) + "\n";
        dadosY  += QString::number(tempo) + ";" + QString::number(dCurrentOutputY) + ";" + QString::number(velRobo.y()) + ";" +
                   QString::number(posRobo.x()/1e3) + ";" + QString::number(posRobo.y()/1e3) + "\n";
//    }
//    else if(outCurrentOutput == W)
//    {
//        dadosVw += QString::number(tempo) + ";" + QString::number(dCurrentOutputW) + ";" + QString::number(velRobo.z()) + "\n";
//        dadosPw += QString::number(tempo) + ";" + QString::number(anguloRobo) + "\n";
        dadosW  += QString::number(tempo) + ";" + QString::number(dCurrentOutputW) + ";" + QString::number(velRobo.z()) + ";" +
                   QString::number(anguloRobo) + "\n";
//    }
}

void systemidentification::on_stopButton_clicked()
{
    outCurrentOutput = None;
    dCurrentOutputX = 0;
    dCurrentOutputY = 0;
    dCurrentOutputW = 0;
    ui->labelStatusIdent->setText(ui->labelStatusIdent->text().section(":", 0,0) + ": Interrupted");
    tmrTimerPRBS->stop();
    tmrTimerStep->stop();
    tmrAtualizaRobo->stop();
    tmrAmostragem->stop();

    if(ui->signalPRBS->isChecked())
    {
        ui->pagePRBSParameters->setEnabled(true);
    }
    else if(ui->signalStep->isChecked())
    {
        ui->pageStepParameter->setEnabled(true);
    }
}

void systemidentification::on_PRBSlinearAmplitudeBox_valueChanged(double arg1)
{
    int base = ui->PRBSbaseValueLinearBox->value();
    if(arg1 > 0)
    {

        chartViewVx->chart()->axes(Qt::Vertical).first()->setRange(base, arg1);
        chartViewVy->chart()->axes(Qt::Vertical).first()->setRange(base, arg1);
    }

    if(arg1 < 0)
    {

        chartViewVx->chart()->axes(Qt::Vertical).first()->setRange(arg1, base);
        chartViewVy->chart()->axes(Qt::Vertical).first()->setRange(arg1, base);
    }


}


void systemidentification::on_PRBSangularAmplitudeBox_valueChanged(double arg1)
{
    int base = ui->PRBSbaseValueAngularBox->value();
    if(arg1 > 0)
    {
        chartViewVw->chart()->axes(Qt::Vertical).first()->setRange(base, arg1);
    }

    if(arg1 < 0)
    {
        chartViewVw->chart()->axes(Qt::Vertical).first()->setRange(arg1, base);
    }
}

void systemidentification::on_STEPlinearAmplitudeBox_valueChanged(double arg1)
{
    if(arg1 > 0)
    {

        chartViewVx->chart()->axes(Qt::Vertical).first()->setRange(0, arg1);
        chartViewVy->chart()->axes(Qt::Vertical).first()->setRange(0, arg1);
    }

    if(arg1 < 0)
    {

        chartViewVx->chart()->axes(Qt::Vertical).first()->setRange(arg1, 0);
        chartViewVy->chart()->axes(Qt::Vertical).first()->setRange(arg1, 0);
    }
}

void systemidentification::on_STEPangularAmplitudeBox_valueChanged(double arg1)
{
    if(arg1 > 0)
    {
        chartViewVw->chart()->axes(Qt::Vertical).first()->setRange(0, arg1);
    }

    if(arg1 < 0)
    {
        chartViewVw->chart()->axes(Qt::Vertical).first()->setRange(arg1, 0);
    }
}

void systemidentification::on_STEPmaximumTimeBox_valueChanged(int arg1)
{
    chartViewVx->chart()->axes(Qt::Horizontal).first()->setRange(0, arg1);
    chartViewVy->chart()->axes(Qt::Horizontal).first()->setRange(0, arg1);
    chartViewVw->chart()->axes(Qt::Horizontal).first()->setRange(0, arg1);
}


QVector2D systemidentification::decompoeVelocidadeRobo(QVector2D &tempVel, Atributos &_robot)
{
    // V-> = r^ * |V|

    float beta, phi = 0.0, rho = 0.0, alfa;
    float teta =  _robot.rotation;
    float _vMax = tempVel.length();//sqrt(pow(tempVel.x(),2) + pow(tempVel.y(),2));

    beta = qAtan(qAbs(tempVel.y())/ qAbs(tempVel.x()));



    if(tempVel.x() > 0 && tempVel.y() > 0);//Primeiro quadrante

    else if(tempVel.x() < 0 && tempVel.y() > 0)//Segundo quadrante
        beta = M_PI - beta;

    else if(tempVel.x() < 0 && tempVel.y() < 0)//Terceiro quadrante
        beta = -M_PI + beta ;

    else if(tempVel.x() > 0 && tempVel.y() < 0)//Quarto quadrante
        beta = -1*beta;

    if(qCeil(beta / M_PI/2.0f) == 1/*qAbs(beta) >= PI/2.0f * 1.1 || qAbs(beta) <= PI/2.0f * 1.1*/)
    {
        if(tempVel.y() < 0)beta = -1*beta;
    }

    else if(beta == 0)
    {
        if(tempVel.x() < 0)beta = M_PI;
    }

    switch (iCalculaQuadrante(teta)) {
    case 1:
    {
        alfa = teta - M_PI/2.0f;

        if(/*phi > 0 && rho*/beta >= 0 /*|| phi < 0 && rho < 0*/)
        {
            phi = qMax(teta,beta) - qMin(teta,beta);//angulo da velocidade com o eixo Y do robô

            rho = qAbs(alfa) + qAbs(beta);//qMax(PI/2.0f, phi) - qMin(PI/2.0f, phi);
            if(rho > M_PI) rho = 2*M_PI - rho;
        }
        else if(beta < 0)
        {
            phi = qAbs(teta) + qAbs(beta);//angulo da velocidade com o eixo Y do robô
            if(phi > M_PI) phi = 2*M_PI - phi;

            rho = qMax(beta,alfa) - qMin(beta,alfa);

        }
    }
        break;

    case 2:
    {
        alfa = teta - M_PI/2.0f;

        if(beta >= 0)
        {
            phi = qMax(teta, beta) - qMin(teta, beta);//angulo da velocidade com o eixo Y do robô
            rho = qMax(alfa, beta) - qMin(alfa, beta);
        }
        else if(beta < 0)
        {
            phi = qAbs(teta) + qAbs(beta);//angulo da velocidade com o eixo Y do robô
            if(phi > M_PI) phi = 2*M_PI - phi;

            rho = qAbs(beta) + qAbs(alfa);
            if(rho > M_PI) rho = 2*M_PI - rho;
        }
    }
        break;

    case 3:
    {
        alfa = 2*M_PI - qAbs(teta) - M_PI/2.0f;

        if(beta >= 0)
        {
            phi = qAbs(beta) + qAbs(teta);
            if(phi > M_PI) phi = 2*M_PI - phi;

            rho = qMax(alfa, beta) - qMin(alfa, beta);
        }
        else if(beta < 0)
        {
            phi = qMax(teta, beta) - qMin(teta, beta);
            rho = qAbs(alfa) + qAbs(beta);
            if(rho > M_PI) rho = 2*M_PI - rho;
        }
    }

        break;

    case 4:
    {
        alfa = M_PI/2.0f + qAbs(teta);

        if(beta >= 0)
        {
            phi = qAbs(beta) + qAbs(teta);
            if(phi > M_PI) phi = 2*M_PI - phi;

            rho = qAbs(beta) + qAbs(alfa);
            if(rho > M_PI) rho = 2*M_PI - rho;
        }
        else if(beta < 0)
        {
            phi = qAbs(qMax(beta, teta)) - qAbs(qMin(beta, teta));
            rho = qAbs(qMax(beta, alfa)) - qAbs(qMin(beta, alfa));
        }
    }

        break;

    default:
        break;
    }

    tempVel.setX(_vMax * qCos(rho));//Rho é o angulo do vetor velocidade com o eixo X do robô
    tempVel.setY(_vMax * qCos(phi));//Phi é o angulo do vetor velocidade com o eixo Y do robô

    return tempVel;
}

int systemidentification::iCalculaQuadrante(double _angulo)
{
    if(_angulo >= 0 && _angulo < M_PI/2.0)//Primeiro
    {
        return 1;
    }
    else if(_angulo > M_PI/2.0 && _angulo < M_PI)//Segundo
    {
        return 2;
    }
    else if(_angulo < -M_PI/2.0 && _angulo > -M_PI)//Terceiro
    {
        return 3;
    }
    else if(_angulo < 0 && _angulo > -M_PI/2.0)//Quarto
    {
        return 4;
    }

    return 0;
}

double systemidentification::dGetStepValue(double amplitude)
{
    double out = 0;
    if(fTStep > ui->STEPriseInstantBox->value()/1e3)//ms
    {
       out = amplitude;
    }
    if(fTStep > ui->STEPmaximumTimeBox->value())
    {
        out = -950;
    }
    return out;
}


void systemidentification::on_signalPRBS_clicked(bool checked)
{
    if(checked == true)
    {
        ui->toolSignals->setItemEnabled(2, false);
        ui->toolSignals->setItemEnabled(1, true);
    }
}

void systemidentification::on_signalStep_clicked(bool checked)
{
    if(checked == true)
    {
        ui->toolSignals->setItemEnabled(1, false);
        ui->toolSignals->setItemEnabled(2, true);
    }
}


void systemidentification::on_saveButton_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save data", "Data_"+QTime::currentTime().toString("hh:mm")+"_", "CSV files (.csv)");

//    vAbrirArquivos(fileName+"Vx.csv", fileVx);
//    vAbrirArquivos(fileName+"Vy.csv", fileVy);
//    vAbrirArquivos(fileName+"Vw.csv", fileVw);
//    vAbrirArquivos(fileName+"Px.csv", filePx);
//    vAbrirArquivos(fileName+"Py.csv", filePy);
//    vAbrirArquivos(fileName+"Pw.csv", filePw);
    vAbrirArquivos(fileName+"X.csv", fileX);
    vAbrirArquivos(fileName+"Y.csv", fileY);
    vAbrirArquivos(fileName+"W.csv", fileW);
    vSalvarDados(dadosX, fileX);
    vSalvarDados(dadosY, fileY);
    vSalvarDados(dadosW, fileW);
//    vSalvarDados(dadosVx, fileVx);
//    vSalvarDados(dadosVy, fileVy);
//    vSalvarDados(dadosVw, fileVw);
//    vSalvarDados(dadosPx, filePx);
//    vSalvarDados(dadosPy, filePy);
//    vSalvarDados(dadosPw, filePw);
}



void systemidentification::on_radCampoReal_clicked()
{
    if(ui->radCampoReal->isChecked())
    {
        ui->PRBSlinearAmplitudeBox->setSuffix(" %");
        ui->PRBSangularAmplitudeBox->setSuffix(" %");
        ui->PRBSbaseValueLinearBox->setSuffix(" %");
        ui->PRBSbaseValueAngularBox->setSuffix(" %");
        ui->STEPlinearAmplitudeBox->setSuffix(" %");
        ui->STEPangularAmplitudeBox->setSuffix(" %");
    }
}

void systemidentification::on_radGrSim_clicked()
{
    if(ui->radGrSim->isChecked())
    {
        ui->PRBSlinearAmplitudeBox->setSuffix(" m/s");
        ui->PRBSangularAmplitudeBox->setSuffix(" rad/s");
        ui->PRBSbaseValueLinearBox->setSuffix(" m/s");
        ui->PRBSbaseValueAngularBox->setSuffix(" rad/s");
        ui->STEPlinearAmplitudeBox->setSuffix(" m/s");
        ui->STEPangularAmplitudeBox->setSuffix(" rad/s");
    }
}
