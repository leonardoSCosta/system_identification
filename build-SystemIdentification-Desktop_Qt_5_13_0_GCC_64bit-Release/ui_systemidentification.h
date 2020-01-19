/********************************************************************************
** Form generated from reading UI file 'systemidentification.ui'
**
** Created by: Qt User Interface Compiler version 5.13.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SYSTEMIDENTIFICATION_H
#define UI_SYSTEMIDENTIFICATION_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "QCustomPlot/qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_systemidentification
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabs;
    QWidget *tabIdentification;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_9;
    QLabel *labelStatusImage;
    QLabel *labelStatusIdent;
    QHBoxLayout *layoutGraphs;
    QCustomPlot *qcpPlotX;
    QCustomPlot *qcpPlotY;
    QCustomPlot *qcpPlotW;
    QVBoxLayout *verticalLayout_4;
    QToolBox *toolSignals;
    QWidget *pageSignals;
    QFormLayout *formLayout_4;
    QRadioButton *signalPRBS;
    QRadioButton *signalGBN;
    QRadioButton *signalStep;
    QRadioButton *signalSine;
    QWidget *pagePRBSParameters;
    QVBoxLayout *verticalLayout_9;
    QDoubleSpinBox *PRBSlinearAmplitudeBox;
    QDoubleSpinBox *PRBSangularAmplitudeBox;
    QDoubleSpinBox *PRBSbaseValueLinearBox;
    QDoubleSpinBox *PRBSbaseValueAngularBox;
    QSpinBox *PRBSswitchingTimeBox;
    QWidget *pageStepParameter;
    QVBoxLayout *verticalLayout_8;
    QDoubleSpinBox *STEPlinearAmplitudeBox;
    QDoubleSpinBox *STEPangularAmplitudeBox;
    QSpinBox *STEPriseInstantBox;
    QSpinBox *STEPmaximumTimeBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *labelTminX;
    QLabel *labelTminXValue;
    QHBoxLayout *horizontalLayout_10;
    QLabel *labelTminY;
    QLabel *labelTminYValue;
    QHBoxLayout *horizontalLayout_11;
    QLabel *labelTminW;
    QLabel *labelTminWValue;
    QWidget *pageGBNParameters;
    QVBoxLayout *verticalLayout_3;
    QDoubleSpinBox *GBNlinearAmplitudeBox;
    QDoubleSpinBox *GBNangularAmplitudeBox;
    QDoubleSpinBox *GBNlinearBaseValueBox;
    QDoubleSpinBox *GBNangularBaseValueBox;
    QHBoxLayout *horizontalLayout_12;
    QDoubleSpinBox *GBNprobabilityBoxX;
    QDoubleSpinBox *GBNprobabilityBoxY;
    QDoubleSpinBox *GBNprobabilityBoxW;
    QSpinBox *GBNSwitchingTimeBox;
    QWidget *pageSineWaveParameters;
    QVBoxLayout *verticalLayout_10;
    QDoubleSpinBox *SineLinearAmplitudeBox;
    QDoubleSpinBox *SineAngularAmplitudeBox;
    QDoubleSpinBox *SineAngularFrequency;
    QLabel *fieldImage;
    QHBoxLayout *horizontalLayout;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *saveButton;
    QSpinBox *robotID;
    QComboBox *robotColor;
    QPushButton *createModel;
    QWidget *tabConfiguration;
    QFormLayout *formLayout;
    QGroupBox *groupRadio;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_2;
    QComboBox *serialPortBox;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label;
    QComboBox *baudRateBox;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *connectRadio;
    QPushButton *refreshPort;
    QGroupBox *groupRadioPacket;
    QVBoxLayout *verticalLayout_6;
    QRadioButton *robofeiPacket;
    QRadioButton *sslrobocupPacket;
    QGroupBox *groupNetworkConfig;
    QVBoxLayout *verticalLayout_7;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_3;
    QComboBox *networkInterfaceBox;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_4;
    QLineEdit *visionIP;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_5;
    QLineEdit *visionPort;
    QPushButton *connectVision;
    QGroupBox *groupOthers;
    QFormLayout *formLayout_2;
    QCheckBox *antialiasingCheck;
    QRadioButton *radCampoReal;
    QRadioButton *radGrSim;
    QGroupBox *groupInputExcitation;
    QFormLayout *formLayout_5;
    QRadioButton *individualExcitation;
    QRadioButton *simultaneousExcitation;
    QSpinBox *samplingTime;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *systemidentification)
    {
        if (systemidentification->objectName().isEmpty())
            systemidentification->setObjectName(QString::fromUtf8("systemidentification"));
        systemidentification->setWindowModality(Qt::NonModal);
        systemidentification->resize(1019, 717);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(systemidentification->sizePolicy().hasHeightForWidth());
        systemidentification->setSizePolicy(sizePolicy);
        QPalette palette;
        QBrush brush(QColor(255, 255, 255, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush1(QColor(46, 52, 54, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush1);
        QBrush brush2(QColor(69, 78, 81, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Light, brush2);
        QBrush brush3(QColor(57, 65, 67, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Midlight, brush3);
        QBrush brush4(QColor(23, 26, 27, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Dark, brush4);
        QBrush brush5(QColor(30, 34, 36, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Mid, brush5);
        palette.setBrush(QPalette::Active, QPalette::Text, brush);
        palette.setBrush(QPalette::Active, QPalette::BrightText, brush);
        palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        QBrush brush6(QColor(0, 0, 0, 255));
        brush6.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette.setBrush(QPalette::Active, QPalette::Shadow, brush6);
        palette.setBrush(QPalette::Active, QPalette::AlternateBase, brush4);
        QBrush brush7(QColor(255, 255, 220, 255));
        brush7.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::ToolTipBase, brush7);
        palette.setBrush(QPalette::Active, QPalette::ToolTipText, brush6);
        QBrush brush8(QColor(255, 255, 255, 128));
        brush8.setStyle(Qt::SolidPattern);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::Active, QPalette::PlaceholderText, brush8);
#endif
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Light, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::Midlight, brush3);
        palette.setBrush(QPalette::Inactive, QPalette::Dark, brush4);
        palette.setBrush(QPalette::Inactive, QPalette::Mid, brush5);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette.setBrush(QPalette::Inactive, QPalette::BrightText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush6);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Shadow, brush6);
        palette.setBrush(QPalette::Inactive, QPalette::AlternateBase, brush4);
        palette.setBrush(QPalette::Inactive, QPalette::ToolTipBase, brush7);
        palette.setBrush(QPalette::Inactive, QPalette::ToolTipText, brush6);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::Inactive, QPalette::PlaceholderText, brush8);
#endif
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush4);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Light, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::Midlight, brush3);
        palette.setBrush(QPalette::Disabled, QPalette::Dark, brush4);
        palette.setBrush(QPalette::Disabled, QPalette::Mid, brush5);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush4);
        palette.setBrush(QPalette::Disabled, QPalette::BrightText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush4);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Shadow, brush6);
        palette.setBrush(QPalette::Disabled, QPalette::AlternateBase, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::ToolTipBase, brush7);
        palette.setBrush(QPalette::Disabled, QPalette::ToolTipText, brush6);
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
        palette.setBrush(QPalette::Disabled, QPalette::PlaceholderText, brush8);
#endif
        systemidentification->setPalette(palette);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Images/RoboFEILogo.png"), QSize(), QIcon::Normal, QIcon::Off);
        systemidentification->setWindowIcon(icon);
        systemidentification->setWindowOpacity(1.000000000000000);
        systemidentification->setAutoFillBackground(false);
        systemidentification->setIconSize(QSize(30, 30));
        systemidentification->setTabShape(QTabWidget::Rounded);
        centralWidget = new QWidget(systemidentification);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        verticalLayout_2 = new QVBoxLayout(centralWidget);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        tabs = new QTabWidget(centralWidget);
        tabs->setObjectName(QString::fromUtf8("tabs"));
        tabs->setTabPosition(QTabWidget::North);
        tabs->setTabShape(QTabWidget::Rounded);
        tabs->setElideMode(Qt::ElideNone);
        tabs->setDocumentMode(false);
        tabs->setTabsClosable(false);
        tabs->setMovable(false);
        tabs->setTabBarAutoHide(false);
        tabIdentification = new QWidget();
        tabIdentification->setObjectName(QString::fromUtf8("tabIdentification"));
        gridLayout = new QGridLayout(tabIdentification);
        gridLayout->setSpacing(2);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(5);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        labelStatusImage = new QLabel(tabIdentification);
        labelStatusImage->setObjectName(QString::fromUtf8("labelStatusImage"));
        labelStatusImage->setMaximumSize(QSize(40, 40));
        labelStatusImage->setPixmap(QPixmap(QString::fromUtf8(":/Images/Leds/square_green.svg")));
        labelStatusImage->setScaledContents(true);

        horizontalLayout_9->addWidget(labelStatusImage);

        labelStatusIdent = new QLabel(tabIdentification);
        labelStatusIdent->setObjectName(QString::fromUtf8("labelStatusIdent"));
        labelStatusIdent->setMaximumSize(QSize(400, 50));

        horizontalLayout_9->addWidget(labelStatusIdent);


        gridLayout->addLayout(horizontalLayout_9, 0, 1, 1, 1);

        layoutGraphs = new QHBoxLayout();
        layoutGraphs->setSpacing(0);
        layoutGraphs->setObjectName(QString::fromUtf8("layoutGraphs"));
        qcpPlotX = new QCustomPlot(tabIdentification);
        qcpPlotX->setObjectName(QString::fromUtf8("qcpPlotX"));
        qcpPlotX->setMinimumSize(QSize(0, 250));
        qcpPlotX->setMaximumSize(QSize(16777215, 270));

        layoutGraphs->addWidget(qcpPlotX);

        qcpPlotY = new QCustomPlot(tabIdentification);
        qcpPlotY->setObjectName(QString::fromUtf8("qcpPlotY"));
        qcpPlotY->setMinimumSize(QSize(0, 250));
        qcpPlotY->setMaximumSize(QSize(16777215, 270));

        layoutGraphs->addWidget(qcpPlotY);

        qcpPlotW = new QCustomPlot(tabIdentification);
        qcpPlotW->setObjectName(QString::fromUtf8("qcpPlotW"));
        qcpPlotW->setMinimumSize(QSize(0, 250));
        qcpPlotW->setMaximumSize(QSize(16777215, 270));

        layoutGraphs->addWidget(qcpPlotW);


        gridLayout->addLayout(layoutGraphs, 3, 0, 1, 1);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        toolSignals = new QToolBox(tabIdentification);
        toolSignals->setObjectName(QString::fromUtf8("toolSignals"));
        toolSignals->setEnabled(true);
        QSizePolicy sizePolicy1(QSizePolicy::Minimum, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(toolSignals->sizePolicy().hasHeightForWidth());
        toolSignals->setSizePolicy(sizePolicy1);
        toolSignals->setMinimumSize(QSize(0, 0));
        toolSignals->setMaximumSize(QSize(400, 1000));
        toolSignals->setFrameShape(QFrame::StyledPanel);
        toolSignals->setFrameShadow(QFrame::Plain);
        toolSignals->setLineWidth(1);
        toolSignals->setMidLineWidth(0);
        pageSignals = new QWidget();
        pageSignals->setObjectName(QString::fromUtf8("pageSignals"));
        pageSignals->setGeometry(QRect(0, 0, 398, 268));
        formLayout_4 = new QFormLayout(pageSignals);
        formLayout_4->setSpacing(6);
        formLayout_4->setContentsMargins(11, 11, 11, 11);
        formLayout_4->setObjectName(QString::fromUtf8("formLayout_4"));
        formLayout_4->setHorizontalSpacing(2);
        formLayout_4->setVerticalSpacing(2);
        formLayout_4->setContentsMargins(1, 1, 1, 1);
        signalPRBS = new QRadioButton(pageSignals);
        signalPRBS->setObjectName(QString::fromUtf8("signalPRBS"));
        signalPRBS->setChecked(true);

        formLayout_4->setWidget(0, QFormLayout::LabelRole, signalPRBS);

        signalGBN = new QRadioButton(pageSignals);
        signalGBN->setObjectName(QString::fromUtf8("signalGBN"));

        formLayout_4->setWidget(0, QFormLayout::FieldRole, signalGBN);

        signalStep = new QRadioButton(pageSignals);
        signalStep->setObjectName(QString::fromUtf8("signalStep"));

        formLayout_4->setWidget(1, QFormLayout::LabelRole, signalStep);

        signalSine = new QRadioButton(pageSignals);
        signalSine->setObjectName(QString::fromUtf8("signalSine"));

        formLayout_4->setWidget(1, QFormLayout::FieldRole, signalSine);

        toolSignals->addItem(pageSignals, QString::fromUtf8("Signals"));
        pagePRBSParameters = new QWidget();
        pagePRBSParameters->setObjectName(QString::fromUtf8("pagePRBSParameters"));
        pagePRBSParameters->setGeometry(QRect(0, 0, 398, 268));
        verticalLayout_9 = new QVBoxLayout(pagePRBSParameters);
        verticalLayout_9->setSpacing(6);
        verticalLayout_9->setContentsMargins(11, 11, 11, 11);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        PRBSlinearAmplitudeBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSlinearAmplitudeBox->setObjectName(QString::fromUtf8("PRBSlinearAmplitudeBox"));
        PRBSlinearAmplitudeBox->setMaximumSize(QSize(380, 25));
        PRBSlinearAmplitudeBox->setAlignment(Qt::AlignCenter);
        PRBSlinearAmplitudeBox->setDecimals(1);
        PRBSlinearAmplitudeBox->setMinimum(-100.000000000000000);
        PRBSlinearAmplitudeBox->setMaximum(100.000000000000000);
        PRBSlinearAmplitudeBox->setSingleStep(0.100000000000000);
        PRBSlinearAmplitudeBox->setValue(1.000000000000000);

        verticalLayout_9->addWidget(PRBSlinearAmplitudeBox);

        PRBSangularAmplitudeBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSangularAmplitudeBox->setObjectName(QString::fromUtf8("PRBSangularAmplitudeBox"));
        PRBSangularAmplitudeBox->setMaximumSize(QSize(380, 25));
        PRBSangularAmplitudeBox->setAlignment(Qt::AlignCenter);
        PRBSangularAmplitudeBox->setDecimals(1);
        PRBSangularAmplitudeBox->setMinimum(-100.000000000000000);
        PRBSangularAmplitudeBox->setMaximum(100.000000000000000);
        PRBSangularAmplitudeBox->setSingleStep(0.100000000000000);
        PRBSangularAmplitudeBox->setValue(1.000000000000000);

        verticalLayout_9->addWidget(PRBSangularAmplitudeBox);

        PRBSbaseValueLinearBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSbaseValueLinearBox->setObjectName(QString::fromUtf8("PRBSbaseValueLinearBox"));
        PRBSbaseValueLinearBox->setMaximumSize(QSize(380, 25));
        PRBSbaseValueLinearBox->setAlignment(Qt::AlignCenter);
        PRBSbaseValueLinearBox->setDecimals(1);
        PRBSbaseValueLinearBox->setMinimum(-100.000000000000000);
        PRBSbaseValueLinearBox->setMaximum(100.000000000000000);
        PRBSbaseValueLinearBox->setSingleStep(0.100000000000000);

        verticalLayout_9->addWidget(PRBSbaseValueLinearBox);

        PRBSbaseValueAngularBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSbaseValueAngularBox->setObjectName(QString::fromUtf8("PRBSbaseValueAngularBox"));
        PRBSbaseValueAngularBox->setMaximumSize(QSize(380, 25));
        PRBSbaseValueAngularBox->setAlignment(Qt::AlignCenter);
        PRBSbaseValueAngularBox->setDecimals(1);
        PRBSbaseValueAngularBox->setMinimum(-100.000000000000000);
        PRBSbaseValueAngularBox->setMaximum(100.000000000000000);

        verticalLayout_9->addWidget(PRBSbaseValueAngularBox);

        PRBSswitchingTimeBox = new QSpinBox(pagePRBSParameters);
        PRBSswitchingTimeBox->setObjectName(QString::fromUtf8("PRBSswitchingTimeBox"));
        PRBSswitchingTimeBox->setMaximumSize(QSize(380, 25));
        PRBSswitchingTimeBox->setAlignment(Qt::AlignCenter);
        PRBSswitchingTimeBox->setMinimum(0);
        PRBSswitchingTimeBox->setMaximum(500);
        PRBSswitchingTimeBox->setValue(100);
        PRBSswitchingTimeBox->setDisplayIntegerBase(10);

        verticalLayout_9->addWidget(PRBSswitchingTimeBox);

        toolSignals->addItem(pagePRBSParameters, QString::fromUtf8("PRBS Parameters"));
        pageStepParameter = new QWidget();
        pageStepParameter->setObjectName(QString::fromUtf8("pageStepParameter"));
        pageStepParameter->setEnabled(true);
        pageStepParameter->setGeometry(QRect(0, 0, 398, 268));
        verticalLayout_8 = new QVBoxLayout(pageStepParameter);
        verticalLayout_8->setSpacing(6);
        verticalLayout_8->setContentsMargins(11, 11, 11, 11);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        STEPlinearAmplitudeBox = new QDoubleSpinBox(pageStepParameter);
        STEPlinearAmplitudeBox->setObjectName(QString::fromUtf8("STEPlinearAmplitudeBox"));
        STEPlinearAmplitudeBox->setMaximumSize(QSize(380, 25));
        STEPlinearAmplitudeBox->setAlignment(Qt::AlignCenter);
        STEPlinearAmplitudeBox->setDecimals(1);
        STEPlinearAmplitudeBox->setMinimum(-100.000000000000000);
        STEPlinearAmplitudeBox->setMaximum(100.000000000000000);
        STEPlinearAmplitudeBox->setSingleStep(0.100000000000000);

        verticalLayout_8->addWidget(STEPlinearAmplitudeBox);

        STEPangularAmplitudeBox = new QDoubleSpinBox(pageStepParameter);
        STEPangularAmplitudeBox->setObjectName(QString::fromUtf8("STEPangularAmplitudeBox"));
        STEPangularAmplitudeBox->setMaximumSize(QSize(380, 25));
        STEPangularAmplitudeBox->setAlignment(Qt::AlignCenter);
        STEPangularAmplitudeBox->setDecimals(1);
        STEPangularAmplitudeBox->setMinimum(-100.000000000000000);
        STEPangularAmplitudeBox->setMaximum(100.000000000000000);
        STEPangularAmplitudeBox->setSingleStep(0.100000000000000);

        verticalLayout_8->addWidget(STEPangularAmplitudeBox);

        STEPriseInstantBox = new QSpinBox(pageStepParameter);
        STEPriseInstantBox->setObjectName(QString::fromUtf8("STEPriseInstantBox"));
        STEPriseInstantBox->setMaximumSize(QSize(380, 25));
        STEPriseInstantBox->setAlignment(Qt::AlignCenter);
        STEPriseInstantBox->setMaximum(1000);

        verticalLayout_8->addWidget(STEPriseInstantBox);

        STEPmaximumTimeBox = new QSpinBox(pageStepParameter);
        STEPmaximumTimeBox->setObjectName(QString::fromUtf8("STEPmaximumTimeBox"));
        STEPmaximumTimeBox->setMaximumSize(QSize(380, 25));
        STEPmaximumTimeBox->setAlignment(Qt::AlignCenter);
        STEPmaximumTimeBox->setMinimum(1);
        STEPmaximumTimeBox->setMaximum(10);

        verticalLayout_8->addWidget(STEPmaximumTimeBox);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        labelTminX = new QLabel(pageStepParameter);
        labelTminX->setObjectName(QString::fromUtf8("labelTminX"));
        labelTminX->setMaximumSize(QSize(60, 25));
        QFont font;
        font.setPointSize(11);
        labelTminX->setFont(font);

        horizontalLayout_2->addWidget(labelTminX);

        labelTminXValue = new QLabel(pageStepParameter);
        labelTminXValue->setObjectName(QString::fromUtf8("labelTminXValue"));
        labelTminXValue->setMaximumSize(QSize(60, 25));

        horizontalLayout_2->addWidget(labelTminXValue);


        verticalLayout_8->addLayout(horizontalLayout_2);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setSpacing(0);
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        labelTminY = new QLabel(pageStepParameter);
        labelTminY->setObjectName(QString::fromUtf8("labelTminY"));
        labelTminY->setMaximumSize(QSize(60, 25));
        labelTminY->setFont(font);

        horizontalLayout_10->addWidget(labelTminY);

        labelTminYValue = new QLabel(pageStepParameter);
        labelTminYValue->setObjectName(QString::fromUtf8("labelTminYValue"));
        labelTminYValue->setMaximumSize(QSize(60, 25));

        horizontalLayout_10->addWidget(labelTminYValue);


        verticalLayout_8->addLayout(horizontalLayout_10);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setSpacing(0);
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        labelTminW = new QLabel(pageStepParameter);
        labelTminW->setObjectName(QString::fromUtf8("labelTminW"));
        labelTminW->setMaximumSize(QSize(60, 25));
        labelTminW->setFont(font);

        horizontalLayout_11->addWidget(labelTminW);

        labelTminWValue = new QLabel(pageStepParameter);
        labelTminWValue->setObjectName(QString::fromUtf8("labelTminWValue"));
        labelTminWValue->setMaximumSize(QSize(60, 25));

        horizontalLayout_11->addWidget(labelTminWValue);


        verticalLayout_8->addLayout(horizontalLayout_11);

        toolSignals->addItem(pageStepParameter, QString::fromUtf8("Step Parameters"));
        pageGBNParameters = new QWidget();
        pageGBNParameters->setObjectName(QString::fromUtf8("pageGBNParameters"));
        pageGBNParameters->setGeometry(QRect(0, 0, 398, 268));
        verticalLayout_3 = new QVBoxLayout(pageGBNParameters);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        GBNlinearAmplitudeBox = new QDoubleSpinBox(pageGBNParameters);
        GBNlinearAmplitudeBox->setObjectName(QString::fromUtf8("GBNlinearAmplitudeBox"));
        GBNlinearAmplitudeBox->setMaximumSize(QSize(380, 25));
        GBNlinearAmplitudeBox->setAlignment(Qt::AlignCenter);
        GBNlinearAmplitudeBox->setDecimals(1);
        GBNlinearAmplitudeBox->setMinimum(-100.000000000000000);
        GBNlinearAmplitudeBox->setMaximum(100.000000000000000);
        GBNlinearAmplitudeBox->setSingleStep(0.100000000000000);
        GBNlinearAmplitudeBox->setValue(1.000000000000000);

        verticalLayout_3->addWidget(GBNlinearAmplitudeBox);

        GBNangularAmplitudeBox = new QDoubleSpinBox(pageGBNParameters);
        GBNangularAmplitudeBox->setObjectName(QString::fromUtf8("GBNangularAmplitudeBox"));
        GBNangularAmplitudeBox->setMaximumSize(QSize(380, 25));
        GBNangularAmplitudeBox->setAlignment(Qt::AlignCenter);
        GBNangularAmplitudeBox->setDecimals(1);
        GBNangularAmplitudeBox->setMinimum(-100.000000000000000);
        GBNangularAmplitudeBox->setMaximum(100.000000000000000);
        GBNangularAmplitudeBox->setSingleStep(0.100000000000000);
        GBNangularAmplitudeBox->setValue(10.000000000000000);

        verticalLayout_3->addWidget(GBNangularAmplitudeBox);

        GBNlinearBaseValueBox = new QDoubleSpinBox(pageGBNParameters);
        GBNlinearBaseValueBox->setObjectName(QString::fromUtf8("GBNlinearBaseValueBox"));
        GBNlinearBaseValueBox->setMaximumSize(QSize(380, 25));
        GBNlinearBaseValueBox->setAlignment(Qt::AlignCenter);
        GBNlinearBaseValueBox->setDecimals(1);
        GBNlinearBaseValueBox->setMinimum(-100.000000000000000);
        GBNlinearBaseValueBox->setMaximum(100.000000000000000);
        GBNlinearBaseValueBox->setSingleStep(0.100000000000000);

        verticalLayout_3->addWidget(GBNlinearBaseValueBox);

        GBNangularBaseValueBox = new QDoubleSpinBox(pageGBNParameters);
        GBNangularBaseValueBox->setObjectName(QString::fromUtf8("GBNangularBaseValueBox"));
        GBNangularBaseValueBox->setMaximumSize(QSize(380, 25));
        GBNangularBaseValueBox->setAlignment(Qt::AlignCenter);
        GBNangularBaseValueBox->setDecimals(1);
        GBNangularBaseValueBox->setMinimum(-100.000000000000000);
        GBNangularBaseValueBox->setMaximum(100.000000000000000);
        GBNangularBaseValueBox->setSingleStep(0.100000000000000);

        verticalLayout_3->addWidget(GBNangularBaseValueBox);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setSpacing(2);
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        GBNprobabilityBoxX = new QDoubleSpinBox(pageGBNParameters);
        GBNprobabilityBoxX->setObjectName(QString::fromUtf8("GBNprobabilityBoxX"));
        GBNprobabilityBoxX->setMaximumSize(QSize(200, 25));
        GBNprobabilityBoxX->setAlignment(Qt::AlignCenter);
        GBNprobabilityBoxX->setDecimals(3);
        GBNprobabilityBoxX->setMaximum(1.000000000000000);
        GBNprobabilityBoxX->setSingleStep(0.001000000000000);
        GBNprobabilityBoxX->setValue(0.500000000000000);

        horizontalLayout_12->addWidget(GBNprobabilityBoxX);

        GBNprobabilityBoxY = new QDoubleSpinBox(pageGBNParameters);
        GBNprobabilityBoxY->setObjectName(QString::fromUtf8("GBNprobabilityBoxY"));
        GBNprobabilityBoxY->setMaximumSize(QSize(90, 16777215));
        GBNprobabilityBoxY->setAlignment(Qt::AlignCenter);
        GBNprobabilityBoxY->setDecimals(3);
        GBNprobabilityBoxY->setMaximum(1.000000000000000);
        GBNprobabilityBoxY->setSingleStep(0.001000000000000);
        GBNprobabilityBoxY->setValue(0.500000000000000);

        horizontalLayout_12->addWidget(GBNprobabilityBoxY);

        GBNprobabilityBoxW = new QDoubleSpinBox(pageGBNParameters);
        GBNprobabilityBoxW->setObjectName(QString::fromUtf8("GBNprobabilityBoxW"));
        GBNprobabilityBoxW->setMaximumSize(QSize(90, 16777215));
        GBNprobabilityBoxW->setAlignment(Qt::AlignCenter);
        GBNprobabilityBoxW->setDecimals(3);
        GBNprobabilityBoxW->setMaximum(1.000000000000000);
        GBNprobabilityBoxW->setSingleStep(0.001000000000000);
        GBNprobabilityBoxW->setValue(0.500000000000000);

        horizontalLayout_12->addWidget(GBNprobabilityBoxW);


        verticalLayout_3->addLayout(horizontalLayout_12);

        GBNSwitchingTimeBox = new QSpinBox(pageGBNParameters);
        GBNSwitchingTimeBox->setObjectName(QString::fromUtf8("GBNSwitchingTimeBox"));
        GBNSwitchingTimeBox->setMaximumSize(QSize(380, 25));
        GBNSwitchingTimeBox->setFrame(true);
        GBNSwitchingTimeBox->setAlignment(Qt::AlignCenter);
        GBNSwitchingTimeBox->setReadOnly(false);
        GBNSwitchingTimeBox->setButtonSymbols(QAbstractSpinBox::UpDownArrows);
        GBNSwitchingTimeBox->setMaximum(500);
        GBNSwitchingTimeBox->setValue(100);

        verticalLayout_3->addWidget(GBNSwitchingTimeBox);

        toolSignals->addItem(pageGBNParameters, QString::fromUtf8("GBN Parameters"));
        pageSineWaveParameters = new QWidget();
        pageSineWaveParameters->setObjectName(QString::fromUtf8("pageSineWaveParameters"));
        pageSineWaveParameters->setGeometry(QRect(0, 0, 398, 268));
        verticalLayout_10 = new QVBoxLayout(pageSineWaveParameters);
        verticalLayout_10->setSpacing(6);
        verticalLayout_10->setContentsMargins(11, 11, 11, 11);
        verticalLayout_10->setObjectName(QString::fromUtf8("verticalLayout_10"));
        SineLinearAmplitudeBox = new QDoubleSpinBox(pageSineWaveParameters);
        SineLinearAmplitudeBox->setObjectName(QString::fromUtf8("SineLinearAmplitudeBox"));
        SineLinearAmplitudeBox->setMaximumSize(QSize(380, 16777215));
        SineLinearAmplitudeBox->setAlignment(Qt::AlignCenter);
        SineLinearAmplitudeBox->setDecimals(1);
        SineLinearAmplitudeBox->setMinimum(-100.000000000000000);
        SineLinearAmplitudeBox->setMaximum(100.000000000000000);
        SineLinearAmplitudeBox->setSingleStep(0.100000000000000);
        SineLinearAmplitudeBox->setValue(1.000000000000000);

        verticalLayout_10->addWidget(SineLinearAmplitudeBox);

        SineAngularAmplitudeBox = new QDoubleSpinBox(pageSineWaveParameters);
        SineAngularAmplitudeBox->setObjectName(QString::fromUtf8("SineAngularAmplitudeBox"));
        SineAngularAmplitudeBox->setMaximumSize(QSize(380, 16777215));
        SineAngularAmplitudeBox->setAlignment(Qt::AlignCenter);
        SineAngularAmplitudeBox->setDecimals(1);
        SineAngularAmplitudeBox->setMinimum(-100.000000000000000);
        SineAngularAmplitudeBox->setSingleStep(0.100000000000000);
        SineAngularAmplitudeBox->setValue(10.000000000000000);

        verticalLayout_10->addWidget(SineAngularAmplitudeBox);

        SineAngularFrequency = new QDoubleSpinBox(pageSineWaveParameters);
        SineAngularFrequency->setObjectName(QString::fromUtf8("SineAngularFrequency"));
        SineAngularFrequency->setMaximumSize(QSize(380, 16777215));
        SineAngularFrequency->setAlignment(Qt::AlignCenter);
        SineAngularFrequency->setDecimals(1);
        SineAngularFrequency->setMinimum(1.000000000000000);
        SineAngularFrequency->setMaximum(1000.000000000000000);
        SineAngularFrequency->setValue(1.000000000000000);

        verticalLayout_10->addWidget(SineAngularFrequency);

        toolSignals->addItem(pageSineWaveParameters, QString::fromUtf8("Sine Wave Parameters"));

        verticalLayout_4->addWidget(toolSignals);


        gridLayout->addLayout(verticalLayout_4, 2, 1, 2, 1);

        fieldImage = new QLabel(tabIdentification);
        fieldImage->setObjectName(QString::fromUtf8("fieldImage"));
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(fieldImage->sizePolicy().hasHeightForWidth());
        fieldImage->setSizePolicy(sizePolicy2);
        fieldImage->setMinimumSize(QSize(200, 200));
        fieldImage->setMaximumSize(QSize(1200, 600));
        fieldImage->setFrameShape(QFrame::StyledPanel);
        fieldImage->setFrameShadow(QFrame::Raised);
        fieldImage->setLineWidth(0);
        fieldImage->setMidLineWidth(0);
        fieldImage->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(fieldImage, 1, 0, 2, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(2);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        startButton = new QPushButton(tabIdentification);
        startButton->setObjectName(QString::fromUtf8("startButton"));
        sizePolicy.setHeightForWidth(startButton->sizePolicy().hasHeightForWidth());
        startButton->setSizePolicy(sizePolicy);
        startButton->setMinimumSize(QSize(55, 0));
        startButton->setMaximumSize(QSize(238, 50));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Images/Leds/circle_green.svg"), QSize(), QIcon::Normal, QIcon::Off);
        startButton->setIcon(icon1);
        startButton->setIconSize(QSize(40, 40));

        horizontalLayout->addWidget(startButton);

        stopButton = new QPushButton(tabIdentification);
        stopButton->setObjectName(QString::fromUtf8("stopButton"));
        sizePolicy.setHeightForWidth(stopButton->sizePolicy().hasHeightForWidth());
        stopButton->setSizePolicy(sizePolicy);
        stopButton->setMinimumSize(QSize(55, 0));
        stopButton->setMaximumSize(QSize(238, 50));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Images/Leds/circle_red.svg"), QSize(), QIcon::Normal, QIcon::Off);
        stopButton->setIcon(icon2);
        stopButton->setIconSize(QSize(40, 40));

        horizontalLayout->addWidget(stopButton);

        saveButton = new QPushButton(tabIdentification);
        saveButton->setObjectName(QString::fromUtf8("saveButton"));
        sizePolicy.setHeightForWidth(saveButton->sizePolicy().hasHeightForWidth());
        saveButton->setSizePolicy(sizePolicy);
        saveButton->setMinimumSize(QSize(55, 0));
        saveButton->setMaximumSize(QSize(238, 50));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/Images/salvar.png"), QSize(), QIcon::Normal, QIcon::Off);
        saveButton->setIcon(icon3);
        saveButton->setIconSize(QSize(40, 40));

        horizontalLayout->addWidget(saveButton);

        robotID = new QSpinBox(tabIdentification);
        robotID->setObjectName(QString::fromUtf8("robotID"));
        sizePolicy.setHeightForWidth(robotID->sizePolicy().hasHeightForWidth());
        robotID->setSizePolicy(sizePolicy);
        robotID->setMinimumSize(QSize(105, 50));
        robotID->setMaximumSize(QSize(239, 50));
        robotID->setLayoutDirection(Qt::LeftToRight);
        robotID->setAlignment(Qt::AlignCenter);
        robotID->setMaximum(11);

        horizontalLayout->addWidget(robotID);

        robotColor = new QComboBox(tabIdentification);
        robotColor->setObjectName(QString::fromUtf8("robotColor"));
        sizePolicy.setHeightForWidth(robotColor->sizePolicy().hasHeightForWidth());
        robotColor->setSizePolicy(sizePolicy);
        robotColor->setMaximumSize(QSize(239, 50));
        robotColor->setIconSize(QSize(40, 40));
        robotColor->setFrame(true);

        horizontalLayout->addWidget(robotColor);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        createModel = new QPushButton(tabIdentification);
        createModel->setObjectName(QString::fromUtf8("createModel"));
        createModel->setEnabled(true);
        sizePolicy.setHeightForWidth(createModel->sizePolicy().hasHeightForWidth());
        createModel->setSizePolicy(sizePolicy);
        createModel->setMinimumSize(QSize(180, 50));
        createModel->setMaximumSize(QSize(200, 50));
        createModel->setCursor(QCursor(Qt::ArrowCursor));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/Images/matlabicon_256.png"), QSize(), QIcon::Normal, QIcon::Off);
        createModel->setIcon(icon4);
        createModel->setIconSize(QSize(40, 40));
        createModel->setCheckable(false);
        createModel->setChecked(false);
        createModel->setAutoDefault(false);
        createModel->setFlat(false);

        gridLayout->addWidget(createModel, 1, 1, 1, 1);

        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/Images/Ident.png"), QSize(), QIcon::Normal, QIcon::Off);
        tabs->addTab(tabIdentification, icon5, QString());
        tabConfiguration = new QWidget();
        tabConfiguration->setObjectName(QString::fromUtf8("tabConfiguration"));
        formLayout = new QFormLayout(tabConfiguration);
        formLayout->setSpacing(6);
        formLayout->setContentsMargins(11, 11, 11, 11);
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        groupRadio = new QGroupBox(tabConfiguration);
        groupRadio->setObjectName(QString::fromUtf8("groupRadio"));
        sizePolicy.setHeightForWidth(groupRadio->sizePolicy().hasHeightForWidth());
        groupRadio->setSizePolicy(sizePolicy);
        groupRadio->setMinimumSize(QSize(0, 150));
        groupRadio->setMaximumSize(QSize(250, 150));
        verticalLayout_5 = new QVBoxLayout(groupRadio);
        verticalLayout_5->setSpacing(6);
        verticalLayout_5->setContentsMargins(11, 11, 11, 11);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_2 = new QLabel(groupRadio);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_4->addWidget(label_2);

        serialPortBox = new QComboBox(groupRadio);
        serialPortBox->setObjectName(QString::fromUtf8("serialPortBox"));

        horizontalLayout_4->addWidget(serialPortBox);


        verticalLayout_5->addLayout(horizontalLayout_4);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label = new QLabel(groupRadio);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_3->addWidget(label);

        baudRateBox = new QComboBox(groupRadio);
        baudRateBox->setObjectName(QString::fromUtf8("baudRateBox"));

        horizontalLayout_3->addWidget(baudRateBox);


        verticalLayout_5->addLayout(horizontalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        connectRadio = new QPushButton(groupRadio);
        connectRadio->setObjectName(QString::fromUtf8("connectRadio"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(connectRadio->sizePolicy().hasHeightForWidth());
        connectRadio->setSizePolicy(sizePolicy3);
        connectRadio->setMinimumSize(QSize(100, 25));
        connectRadio->setMaximumSize(QSize(120, 25));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/Images/connect.png"), QSize(), QIcon::Normal, QIcon::Off);
        connectRadio->setIcon(icon6);

        horizontalLayout_5->addWidget(connectRadio);

        refreshPort = new QPushButton(groupRadio);
        refreshPort->setObjectName(QString::fromUtf8("refreshPort"));
        QSizePolicy sizePolicy4(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(refreshPort->sizePolicy().hasHeightForWidth());
        refreshPort->setSizePolicy(sizePolicy4);
        refreshPort->setMinimumSize(QSize(120, 25));
        refreshPort->setMaximumSize(QSize(150, 25));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/Images/refresh.png"), QSize(), QIcon::Normal, QIcon::Off);
        refreshPort->setIcon(icon7);

        horizontalLayout_5->addWidget(refreshPort);


        verticalLayout_5->addLayout(horizontalLayout_5);


        formLayout->setWidget(0, QFormLayout::LabelRole, groupRadio);

        groupRadioPacket = new QGroupBox(tabConfiguration);
        groupRadioPacket->setObjectName(QString::fromUtf8("groupRadioPacket"));
        QSizePolicy sizePolicy5(QSizePolicy::Preferred, QSizePolicy::Maximum);
        sizePolicy5.setHorizontalStretch(0);
        sizePolicy5.setVerticalStretch(0);
        sizePolicy5.setHeightForWidth(groupRadioPacket->sizePolicy().hasHeightForWidth());
        groupRadioPacket->setSizePolicy(sizePolicy5);
        groupRadioPacket->setMinimumSize(QSize(200, 150));
        groupRadioPacket->setMaximumSize(QSize(215, 100));
        verticalLayout_6 = new QVBoxLayout(groupRadioPacket);
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setContentsMargins(11, 11, 11, 11);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        robofeiPacket = new QRadioButton(groupRadioPacket);
        robofeiPacket->setObjectName(QString::fromUtf8("robofeiPacket"));
        robofeiPacket->setIcon(icon);
        robofeiPacket->setChecked(true);

        verticalLayout_6->addWidget(robofeiPacket);

        sslrobocupPacket = new QRadioButton(groupRadioPacket);
        sslrobocupPacket->setObjectName(QString::fromUtf8("sslrobocupPacket"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/Images/ssl.png"), QSize(), QIcon::Normal, QIcon::Off);
        sslrobocupPacket->setIcon(icon8);

        verticalLayout_6->addWidget(sslrobocupPacket);


        formLayout->setWidget(0, QFormLayout::FieldRole, groupRadioPacket);

        groupNetworkConfig = new QGroupBox(tabConfiguration);
        groupNetworkConfig->setObjectName(QString::fromUtf8("groupNetworkConfig"));
        sizePolicy.setHeightForWidth(groupNetworkConfig->sizePolicy().hasHeightForWidth());
        groupNetworkConfig->setSizePolicy(sizePolicy);
        groupNetworkConfig->setMinimumSize(QSize(0, 150));
        groupNetworkConfig->setMaximumSize(QSize(250, 150));
        verticalLayout_7 = new QVBoxLayout(groupNetworkConfig);
        verticalLayout_7->setSpacing(6);
        verticalLayout_7->setContentsMargins(11, 11, 11, 11);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_3 = new QLabel(groupNetworkConfig);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_6->addWidget(label_3);

        networkInterfaceBox = new QComboBox(groupNetworkConfig);
        networkInterfaceBox->setObjectName(QString::fromUtf8("networkInterfaceBox"));

        horizontalLayout_6->addWidget(networkInterfaceBox);


        verticalLayout_7->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_4 = new QLabel(groupNetworkConfig);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_7->addWidget(label_4);

        visionIP = new QLineEdit(groupNetworkConfig);
        visionIP->setObjectName(QString::fromUtf8("visionIP"));
        visionIP->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(visionIP);


        verticalLayout_7->addLayout(horizontalLayout_7);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_5 = new QLabel(groupNetworkConfig);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_8->addWidget(label_5);

        visionPort = new QLineEdit(groupNetworkConfig);
        visionPort->setObjectName(QString::fromUtf8("visionPort"));
        visionPort->setAlignment(Qt::AlignCenter);

        horizontalLayout_8->addWidget(visionPort);


        verticalLayout_7->addLayout(horizontalLayout_8);

        connectVision = new QPushButton(groupNetworkConfig);
        connectVision->setObjectName(QString::fromUtf8("connectVision"));
        connectVision->setIcon(icon6);

        verticalLayout_7->addWidget(connectVision);


        formLayout->setWidget(1, QFormLayout::LabelRole, groupNetworkConfig);

        groupOthers = new QGroupBox(tabConfiguration);
        groupOthers->setObjectName(QString::fromUtf8("groupOthers"));
        sizePolicy.setHeightForWidth(groupOthers->sizePolicy().hasHeightForWidth());
        groupOthers->setSizePolicy(sizePolicy);
        groupOthers->setMinimumSize(QSize(0, 150));
        groupOthers->setMaximumSize(QSize(215, 160));
        formLayout_2 = new QFormLayout(groupOthers);
        formLayout_2->setSpacing(6);
        formLayout_2->setContentsMargins(11, 11, 11, 11);
        formLayout_2->setObjectName(QString::fromUtf8("formLayout_2"));
        antialiasingCheck = new QCheckBox(groupOthers);
        antialiasingCheck->setObjectName(QString::fromUtf8("antialiasingCheck"));

        formLayout_2->setWidget(0, QFormLayout::LabelRole, antialiasingCheck);

        radCampoReal = new QRadioButton(groupOthers);
        radCampoReal->setObjectName(QString::fromUtf8("radCampoReal"));
        radCampoReal->setChecked(false);

        formLayout_2->setWidget(1, QFormLayout::LabelRole, radCampoReal);

        radGrSim = new QRadioButton(groupOthers);
        radGrSim->setObjectName(QString::fromUtf8("radGrSim"));
        radGrSim->setChecked(true);

        formLayout_2->setWidget(2, QFormLayout::LabelRole, radGrSim);


        formLayout->setWidget(1, QFormLayout::FieldRole, groupOthers);

        groupInputExcitation = new QGroupBox(tabConfiguration);
        groupInputExcitation->setObjectName(QString::fromUtf8("groupInputExcitation"));
        groupInputExcitation->setMaximumSize(QSize(215, 16777215));
        formLayout_5 = new QFormLayout(groupInputExcitation);
        formLayout_5->setSpacing(6);
        formLayout_5->setContentsMargins(11, 11, 11, 11);
        formLayout_5->setObjectName(QString::fromUtf8("formLayout_5"));
        formLayout_5->setHorizontalSpacing(1);
        formLayout_5->setContentsMargins(2, -1, 2, -1);
        individualExcitation = new QRadioButton(groupInputExcitation);
        individualExcitation->setObjectName(QString::fromUtf8("individualExcitation"));
        individualExcitation->setMinimumSize(QSize(90, 25));
        individualExcitation->setMaximumSize(QSize(90, 25));
        individualExcitation->setAutoFillBackground(false);

        formLayout_5->setWidget(0, QFormLayout::LabelRole, individualExcitation);

        simultaneousExcitation = new QRadioButton(groupInputExcitation);
        simultaneousExcitation->setObjectName(QString::fromUtf8("simultaneousExcitation"));
        simultaneousExcitation->setMaximumSize(QSize(115, 16777215));
        simultaneousExcitation->setChecked(true);

        formLayout_5->setWidget(0, QFormLayout::FieldRole, simultaneousExcitation);

        samplingTime = new QSpinBox(groupInputExcitation);
        samplingTime->setObjectName(QString::fromUtf8("samplingTime"));
        samplingTime->setAlignment(Qt::AlignCenter);
        samplingTime->setMinimum(1);
        samplingTime->setMaximum(200);
        samplingTime->setValue(15);

        formLayout_5->setWidget(1, QFormLayout::SpanningRole, samplingTime);


        formLayout->setWidget(2, QFormLayout::FieldRole, groupInputExcitation);

        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/Images/configuracoes.png"), QSize(), QIcon::Normal, QIcon::Off);
        tabs->addTab(tabConfiguration, icon9, QString());

        verticalLayout->addWidget(tabs);


        verticalLayout_2->addLayout(verticalLayout);

        systemidentification->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(systemidentification);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1019, 22));
        menuBar->setDefaultUp(false);
        systemidentification->setMenuBar(menuBar);
        mainToolBar = new QToolBar(systemidentification);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        systemidentification->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(systemidentification);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        systemidentification->setStatusBar(statusBar);

        retranslateUi(systemidentification);

        tabs->setCurrentIndex(0);
        toolSignals->layout()->setSpacing(1);
        createModel->setDefault(false);


        QMetaObject::connectSlotsByName(systemidentification);
    } // setupUi

    void retranslateUi(QMainWindow *systemidentification)
    {
        systemidentification->setWindowTitle(QCoreApplication::translate("systemidentification", "RoboFEI - System Identification", nullptr));
#if QT_CONFIG(whatsthis)
        systemidentification->setWhatsThis(QCoreApplication::translate("systemidentification", "This is the software used in system identification created by the RoboFEI Team.", nullptr));
#endif // QT_CONFIG(whatsthis)
        labelStatusImage->setText(QString());
        labelStatusIdent->setText(QCoreApplication::translate("systemidentification", "Status: ", nullptr));
#if QT_CONFIG(statustip)
        signalPRBS->setStatusTip(QCoreApplication::translate("systemidentification", "Pseudo Random Binary Signal", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(whatsthis)
        signalPRBS->setWhatsThis(QString());
#endif // QT_CONFIG(whatsthis)
#if QT_CONFIG(accessibility)
        signalPRBS->setAccessibleName(QString());
#endif // QT_CONFIG(accessibility)
        signalPRBS->setText(QCoreApplication::translate("systemidentification", "PRBS", nullptr));
#if QT_CONFIG(statustip)
        signalGBN->setStatusTip(QCoreApplication::translate("systemidentification", "Generalized Binary Noise", nullptr));
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(whatsthis)
        signalGBN->setWhatsThis(QString());
#endif // QT_CONFIG(whatsthis)
#if QT_CONFIG(accessibility)
        signalGBN->setAccessibleName(QString());
#endif // QT_CONFIG(accessibility)
        signalGBN->setText(QCoreApplication::translate("systemidentification", "GBN", nullptr));
        signalStep->setText(QCoreApplication::translate("systemidentification", "Step", nullptr));
        signalSine->setText(QCoreApplication::translate("systemidentification", "Sine\n"
"Wave", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pageSignals), QCoreApplication::translate("systemidentification", "Signals", nullptr));
        PRBSlinearAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(X,Y) = ", nullptr));
        PRBSlinearAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " m/s", nullptr));
        PRBSangularAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(\316\270) = ", nullptr));
        PRBSangularAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        PRBSbaseValueLinearBox->setPrefix(QCoreApplication::translate("systemidentification", "Offset(X,Y) = ", nullptr));
        PRBSbaseValueLinearBox->setSuffix(QCoreApplication::translate("systemidentification", " m/s", nullptr));
        PRBSbaseValueAngularBox->setPrefix(QCoreApplication::translate("systemidentification", "Offset(\316\270) = ", nullptr));
        PRBSbaseValueAngularBox->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        PRBSswitchingTimeBox->setSuffix(QCoreApplication::translate("systemidentification", " ms", nullptr));
        PRBSswitchingTimeBox->setPrefix(QCoreApplication::translate("systemidentification", "Switching time = ", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pagePRBSParameters), QCoreApplication::translate("systemidentification", "PRBS Parameters", nullptr));
        STEPlinearAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(X,Y) = ", nullptr));
        STEPlinearAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " m/s", nullptr));
        STEPangularAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(\316\270) = ", nullptr));
        STEPangularAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        STEPriseInstantBox->setSuffix(QCoreApplication::translate("systemidentification", " ms", nullptr));
        STEPriseInstantBox->setPrefix(QCoreApplication::translate("systemidentification", "Rise instant = ", nullptr));
        STEPmaximumTimeBox->setSuffix(QCoreApplication::translate("systemidentification", " s", nullptr));
        STEPmaximumTimeBox->setPrefix(QCoreApplication::translate("systemidentification", "Maximum time = ", nullptr));
        labelTminX->setText(QCoreApplication::translate("systemidentification", "Tmin X  =", nullptr));
        labelTminXValue->setText(QCoreApplication::translate("systemidentification", "0 ms", nullptr));
        labelTminY->setText(QCoreApplication::translate("systemidentification", "Tmin Y  =", nullptr));
        labelTminYValue->setText(QCoreApplication::translate("systemidentification", "0 ms", nullptr));
        labelTminW->setText(QCoreApplication::translate("systemidentification", "Tmin W =", nullptr));
        labelTminWValue->setText(QCoreApplication::translate("systemidentification", "0 ms", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pageStepParameter), QCoreApplication::translate("systemidentification", "Step Parameters", nullptr));
        GBNlinearAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(X,Y) = ", nullptr));
        GBNlinearAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " m/s", nullptr));
        GBNangularAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(\316\270) = ", nullptr));
        GBNangularAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        GBNlinearBaseValueBox->setPrefix(QCoreApplication::translate("systemidentification", "Offset(X,Y) = ", nullptr));
        GBNlinearBaseValueBox->setSuffix(QCoreApplication::translate("systemidentification", " m/s", nullptr));
        GBNangularBaseValueBox->setPrefix(QCoreApplication::translate("systemidentification", "Offset(\316\270) = ", nullptr));
        GBNangularBaseValueBox->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        GBNprobabilityBoxX->setPrefix(QCoreApplication::translate("systemidentification", "Probability | X = ", nullptr));
        GBNprobabilityBoxY->setPrefix(QCoreApplication::translate("systemidentification", "Y = ", nullptr));
        GBNprobabilityBoxW->setPrefix(QCoreApplication::translate("systemidentification", "W = ", nullptr));
        GBNSwitchingTimeBox->setSuffix(QCoreApplication::translate("systemidentification", " ms", nullptr));
        GBNSwitchingTimeBox->setPrefix(QCoreApplication::translate("systemidentification", "Switching time = ", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pageGBNParameters), QCoreApplication::translate("systemidentification", "GBN Parameters", nullptr));
        SineLinearAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(X,Y) = ", nullptr));
        SineLinearAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " m/s", nullptr));
        SineAngularAmplitudeBox->setPrefix(QCoreApplication::translate("systemidentification", "Amplitude(\316\270) = ", nullptr));
        SineAngularAmplitudeBox->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        SineAngularFrequency->setPrefix(QCoreApplication::translate("systemidentification", "Ang. Freq. = ", nullptr));
        SineAngularFrequency->setSuffix(QCoreApplication::translate("systemidentification", " rad/s", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pageSineWaveParameters), QCoreApplication::translate("systemidentification", "Sine Wave Parameters", nullptr));
        fieldImage->setText(QCoreApplication::translate("systemidentification", "Waiting for the first geometry packet", nullptr));
#if QT_CONFIG(whatsthis)
        startButton->setWhatsThis(QString());
#endif // QT_CONFIG(whatsthis)
        startButton->setText(QCoreApplication::translate("systemidentification", "    Start", nullptr));
#if QT_CONFIG(whatsthis)
        stopButton->setWhatsThis(QString());
#endif // QT_CONFIG(whatsthis)
        stopButton->setText(QCoreApplication::translate("systemidentification", "   Stop", nullptr));
#if QT_CONFIG(statustip)
        saveButton->setStatusTip(QString());
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(whatsthis)
        saveButton->setWhatsThis(QCoreApplication::translate("systemidentification", "Save Latest Test", nullptr));
#endif // QT_CONFIG(whatsthis)
        saveButton->setText(QCoreApplication::translate("systemidentification", "   Save", nullptr));
        robotID->setPrefix(QCoreApplication::translate("systemidentification", "Robot ID: ", nullptr));
#if QT_CONFIG(statustip)
        createModel->setStatusTip(QString());
#endif // QT_CONFIG(statustip)
        createModel->setText(QCoreApplication::translate("systemidentification", "Open MatLab App", nullptr));
        tabs->setTabText(tabs->indexOf(tabIdentification), QCoreApplication::translate("systemidentification", "Identification", nullptr));
        groupRadio->setTitle(QCoreApplication::translate("systemidentification", "Radio Configuration", nullptr));
        label_2->setText(QCoreApplication::translate("systemidentification", "Serial Port", nullptr));
        label->setText(QCoreApplication::translate("systemidentification", "Baud Rate", nullptr));
        connectRadio->setText(QCoreApplication::translate("systemidentification", "Connect", nullptr));
        refreshPort->setText(QCoreApplication::translate("systemidentification", "Refresh Port", nullptr));
        groupRadioPacket->setTitle(QCoreApplication::translate("systemidentification", "Radio Packet Type", nullptr));
        robofeiPacket->setText(QCoreApplication::translate("systemidentification", "RoboFEI Packet", nullptr));
#if QT_CONFIG(statustip)
        sslrobocupPacket->setStatusTip(QCoreApplication::translate("systemidentification", "To be implemented", nullptr));
#endif // QT_CONFIG(statustip)
        sslrobocupPacket->setText(QCoreApplication::translate("systemidentification", "SSL RoboCup Packet", nullptr));
        groupNetworkConfig->setTitle(QCoreApplication::translate("systemidentification", "Network Configuration", nullptr));
        label_3->setText(QCoreApplication::translate("systemidentification", "Interface", nullptr));
        label_4->setText(QCoreApplication::translate("systemidentification", "Vision IP", nullptr));
        visionIP->setText(QCoreApplication::translate("systemidentification", "224.5.23.2", nullptr));
        label_5->setText(QCoreApplication::translate("systemidentification", "Vision Port", nullptr));
        visionPort->setText(QCoreApplication::translate("systemidentification", "10020", nullptr));
        connectVision->setText(QCoreApplication::translate("systemidentification", "Connect", nullptr));
        groupOthers->setTitle(QCoreApplication::translate("systemidentification", "Others", nullptr));
        antialiasingCheck->setText(QCoreApplication::translate("systemidentification", "Turn on antialiasing", nullptr));
        radCampoReal->setText(QCoreApplication::translate("systemidentification", "Using on Field ", nullptr));
        radGrSim->setText(QCoreApplication::translate("systemidentification", "Using on grSim", nullptr));
        groupInputExcitation->setTitle(QCoreApplication::translate("systemidentification", "Input Excitation", nullptr));
        individualExcitation->setText(QCoreApplication::translate("systemidentification", "Individual", nullptr));
        simultaneousExcitation->setText(QCoreApplication::translate("systemidentification", "Simultaneous", nullptr));
        samplingTime->setSuffix(QCoreApplication::translate("systemidentification", " ms", nullptr));
        samplingTime->setPrefix(QCoreApplication::translate("systemidentification", "Sampling Time = ", nullptr));
        tabs->setTabText(tabs->indexOf(tabConfiguration), QCoreApplication::translate("systemidentification", "Configuration", nullptr));
    } // retranslateUi

};

namespace Ui {
    class systemidentification: public Ui_systemidentification {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SYSTEMIDENTIFICATION_H
