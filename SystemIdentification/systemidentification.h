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

namespace Ui {
class systemidentification;
}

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

    QElapsedTimer etmFPS;
    QVector<int> iFPSCounter;
    QPixmap *pmFieldImage;
    drawMap *dmField;

    void vConfigureInterface();
private slots:
    void vUpdateInterface();
    void vRobotColorChanged(int index);

//=============================================================== Network ===========================================
private:
    QUdpSocket *udpSSLVision; //Communication socket with ssl vision
    RoboFeiController RoboController;

    void vUpdateField();
    void vDetectRobot(SSL_DetectionFrame frameDeteccao);
    void vUpdateBall(SSL_DetectionFrame frameDeteccao, int nBola);
    void vUpdateAlly(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo);
    void vUpdateOponnent(SSL_DetectionFrame frameDeteccao, Time timeAtual, int nRobo);
    void vUpdateGeometry(SSL_GeometryData frameGeometria, bool &tamanhoCampoMudou);

private slots:
    void vConnectNetwork();
    void vDisconnectNetwork();
    void vProcessVision();

//=============================================================== Radio =============================================
public:
    RadioBase *rdRadio;

private:
    void vConnectSerialPort(const ConfiguracaoRadio &ConfiguracoesRadio);
    void vGetRadioError(const QString &strErro);
    void vGetPacketError(ErrorCode erro);

private slots:
    void vRefreshPorts();
    void vConnectRadio();
    void vDisconnectRadio();
    void vGetSerialPortData();
};

#endif // SYSTEMIDENTIFICATION_H
