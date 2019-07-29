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

#include "Network/robofeicontroller.h"
#include "Radio/radiobase.h"
#include "Ambiente/futbolenvironment.h"
#include "Map/drawmap.h"
#include "Simulador/simulator.h"

#include "PRBSGenerator/prbsgenerator.h"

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
    QVector<int> iFPSCounter;
    QPixmap *pmImagemCampo;
    drawMap *dmCampo;

    QChartView *chartViewVx, *chartViewVy, *chartViewVw;
    QVector<QLineSeries *> *serieVx, *serieVy, *serieVw;

    RoboFei_Simulator *grsimSimulador;

    void vConfiguraInterface();
    QChart *chartConfiguraGrafico(QString _velocidade, QString _unidade, QVector<QLineSeries*> *serie);
    void vAtualizaGraficos();
    void vSalvar();
    void vAbrirArquivos(QString fileName, QFile &file);
    void vSalvarDados(QString dados, QFile &file);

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

    void on_antialiasingCheck_toggled(bool checked);

    void on_PRBSswitchingTimeBox_valueChanged(int arg1);

    void on_stopButton_clicked();

    void on_PRBSlinearAmplitudeBox_valueChanged(double arg1);

    void on_PRBSangularAmplitudeBox_valueChanged(double arg1);

    void on_signalPRBS_clicked(bool checked);

    void on_signalStep_clicked(bool checked);

    void on_STEPlinearAmplitudeBox_valueChanged(double arg1);

    void on_STEPangularAmplitudeBox_valueChanged(double arg1);

    void on_STEPmaximumTimeBox_valueChanged(int arg1);

    void on_saveButton_clicked();

    void on_radCampoReal_clicked();

    void on_radGrSim_clicked();

public:
    double dCurrentOutputX, dCurrentOutputY, dCurrentOutputW;//Stores the current output signal
    Output outCurrentOutput; //Stores the current output being excited

private:
    PRBSGenerator *prbsGenX, *prbsGenY, *prbsGenW;
    QTimer *tmrTimerPRBS, *tmrTimerStep, *tmrAtualizaRobo;
    QTimer *tmrAmostragem;
    QElapsedTimer tempoReal;

    QFile fileX, fileY, fileW;
    QString dadosX, dadosY, dadosW;

    float fTStep;

    QVector2D decompoeVelocidadeRobo(QVector2D &tempVel, Atributos &_robot);
    int iCalculaQuadrante(double _angulo);
    double dGetStepValue(double amplitude);
public slots:
    void vGetPRBSValue();
    void vGetStepValue();
    void vAtualizaRobo();
    void vAmostrar();
};

#endif // SYSTEMIDENTIFICATION_H
