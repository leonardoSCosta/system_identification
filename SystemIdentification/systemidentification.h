#ifndef SYSTEMIDENTIFICATION_H
#define SYSTEMIDENTIFICATION_H

#include <QMainWindow>
#include <QDebug>
#include <QDesktopWidget>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include <QMutex>
#include <QMessageBox>
#include <QMouseEvent>
#include <QTableView>
#include <QTableWidget>
#include <QFileDialog>
#include <QVector4D>

#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QScatterSeries>
#include <QValueAxis>

#include <QCustomPlot/qcustomplot.h>

#include "Network/robofeicontroller.h"
#include "Radio/radiobase.h"
#include "Ambiente/futbolenvironment.h"
#include "Map/drawmap.h"
#include "Simulador/simulator.h"

#include "PRBSGenerator/prbsgenerator.h"
#include "GBNGenerator/gbngenerator.h"

#include "Constantes_e_Funcoes_Auxiliares/auxiliar.h"

namespace Ui {
class systemidentification;
}

enum Output
{
    X,
    Y,
    W,
    None
};

using namespace QtCharts;
class systemidentification : public QMainWindow
{
    Q_OBJECT

public:
    explicit systemidentification(QWidget *parent = nullptr);
    ~systemidentification();

private:
    Ui::systemidentification *ui;
    AmbienteCampo *futbolEnvironment;
    QTimer *tmrUpdateInterface;
    int contadorLedInterface, indiceLed;
    QList<QString> strImagens;

    QElapsedTimer etmFPS;
    QElapsedTimer etmTeste;
    QVector<int> iFPSCounter;
    QPixmap *pmImagemCampo;
    drawMap *dmCampo;

    RoboFei_Simulator *grsimSimulador;

    void vConfiguraInterface();
    void vConfiguraGrafico(QString _velocidade, QString _unidade, QCustomPlot *customPlot);
    void vAtualizaGraficos();
    void vResetaGraficos();
    void vSalvar();
    void vAbrirArquivos(QString fileName, QFile &file);
    void vSalvarDados(QString dados, QFile &file);
    void vPreencherParametros(QString path);

private slots:
    void vAtualizaInterface();
    void vCorRoboMudou(int index);

//=============================================================== Network ===========================================
private:
    QUdpSocket *udpSSLVision; //Communication socket with ssl vision
    RoboFeiController RoboController;

    QUdpSocket *udpGrsim;

    void vAtualizaCampo();
    void vDetectaRobo(SSL_DetectionFrame frameDeteccao);
    void vAtualizaBola(SSL_DetectionFrame frameDeteccao, int nBola);
    void vAtualizaAliado(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo);
    void vAtualizaOponente(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo);
    void vAtualizaGeometria(SSL_GeometryData frameGeometria, bool &tamanhoCampoMudou);

private slots:
    void vConectarRede();
    void vDesconectarRede();
    void vProcessaVisao();

//=============================================================== Radio =============================================
public:
    RadioBase *rdRadio;

private:
    void vConectarSerialPort(const ConfiguracaoRadio &ConfiguracoesRadio);
    void vTrataErroRadio(const QString &strErro);
    void vTrataErroPacote(ErrorCode erro);

private slots:
    void vAtualizaPortas();
    void vConectarRadio();
    void vDesconectarRadio();
    void vRecebeDadosSerialPort();
//=============================================================== System identification =============================
private slots:
    void on_startButton_clicked();

    void on_stopButton_clicked();

    void on_saveButton_clicked();

    void on_antialiasingCheck_toggled(bool checked);

    //PRBS
    void on_signalPRBS_clicked(bool checked);
    //PRBS

    //STEP
    void on_signalStep_clicked(bool checked);
    //STEP

    //GBN
    void on_signalGBN_clicked(bool checked);
    //GBN

    //Sine
    void on_signalSine_clicked(bool checked);
    //Sine

    void on_radCampoReal_clicked();

    void on_radGrSim_clicked();

public:
    double dCurrentOutputX, dCurrentOutputY, dCurrentOutputW;//Stores the current output signal
    Output outCurrentOutput; //Stores the current output being excited

private:
    PRBSGenerator *prbsGenX, *prbsGenY, *prbsGenW;
    GBNGenerator  *gbnGenX , *gbnGenY , *gbnGenW ;

    QTimer *tmrTimerPRBS, *tmrTimerStep, *tmrTimerGBN, *tmrTimerSine;
    QTimer *tmrAtualizaRobo;
    QTimer *tmrAmostragem;
    QElapsedTimer tempoReal;

    QFile fileX, fileY, fileW;
    QString dadosX, dadosY, dadosW;

    float fTStep; //Stores the current step response time
    double dTSine; //Stores the current sine wave time
    QVector2D vt2dPosicaoInicial; // Posicao inicial do robo para calcular o deslocamento

    QVector2D decompoeVelocidadeRobo(QVector2D tempVel, Atributos &_robot);
    int iCalculaQuadrante(double _angulo);
    double dGetStepValue(double amplitude);
    double dGetSineValue(double amplitude);

    void vGetIndividualPRBS();
    void vGetSimultaneousPRBS();

    void vGetIndividualGBN();
    void vGetSimultaneousGBN();

public slots:
    void vGetPRBSValue();
    void vGetStepValue();
    void vGetGBNValue();
    void vGetSineValue();
    void vAtualizaRobo();
    void vAmostrar();
};

#endif // SYSTEMIDENTIFICATION_H
