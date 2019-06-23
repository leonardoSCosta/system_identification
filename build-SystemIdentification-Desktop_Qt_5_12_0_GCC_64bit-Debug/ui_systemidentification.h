/********************************************************************************
** Form generated from reading UI file 'systemidentification.ui'
**
** Created by: Qt User Interface Compiler version 5.12.0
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
    QHBoxLayout *horizontalLayout;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *saveButton;
    QSpinBox *robotID;
    QComboBox *robotColor;
    QGroupBox *groupMatlab;
    QVBoxLayout *verticalLayout_4;
    QPushButton *createModel;
    QRadioButton *modelARMAX;
    QRadioButton *modelTransferFunction;
    QRadioButton *modelStateSpace;
    QLabel *fieldImage;
    QHBoxLayout *layoutGraphs;
    QToolBox *toolSignals;
    QWidget *pageSignals;
    QFormLayout *formLayout_4;
    QRadioButton *signalPRBS;
    QRadioButton *signalGBN;
    QRadioButton *signalStep;
    QHBoxLayout *horizontalLayout_2;
    QRadioButton *signalOther;
    QPushButton *defineSignal;
    QWidget *pagePRBSParameters;
    QFormLayout *formLayout_3;
    QLabel *label_6;
    QDoubleSpinBox *PRBSlinearAmplitudeBox;
    QLabel *label_7;
    QDoubleSpinBox *PRBSbaseValueBox;
    QLabel *label_8;
    QSpinBox *PRBSswitchingTimeBox;
    QLabel *label_9;
    QDoubleSpinBox *PRBSangularAmplitudeBox;
    QWidget *pageStepParameter;
    QFormLayout *formLayout_5;
    QLabel *label_10;
    QDoubleSpinBox *STEPlinearAmplitudeBox;
    QLabel *label_11;
    QDoubleSpinBox *STEPangularAmplitudeBox;
    QLabel *label_12;
    QSpinBox *STEPriseInstantBox;
    QLabel *label_13;
    QSpinBox *STEPmaximumTimeBox;
    QLabel *labelTminX;
    QLabel *labelTminY;
    QLabel *labelTminW;
    QLabel *labelTminXValue;
    QLabel *labelTminYValue;
    QLabel *labelTminWValue;
    QHBoxLayout *horizontalLayout_9;
    QLabel *labelStatusImage;
    QLabel *labelStatusIdent;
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
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *systemidentification)
    {
        if (systemidentification->objectName().isEmpty())
            systemidentification->setObjectName(QString::fromUtf8("systemidentification"));
        systemidentification->setWindowModality(Qt::NonModal);
        systemidentification->resize(601, 549);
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
        palette.setBrush(QPalette::Active, QPalette::PlaceholderText, brush8);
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
        palette.setBrush(QPalette::Inactive, QPalette::PlaceholderText, brush8);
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
        palette.setBrush(QPalette::Disabled, QPalette::PlaceholderText, brush8);
        systemidentification->setPalette(palette);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Imagens/RoboFEILogo.png"), QSize(), QIcon::Normal, QIcon::Off);
        systemidentification->setWindowIcon(icon);
        systemidentification->setWindowOpacity(1.000000000000000);
        systemidentification->setAutoFillBackground(false);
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
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(2);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        startButton = new QPushButton(tabIdentification);
        startButton->setObjectName(QString::fromUtf8("startButton"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Maximum);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(startButton->sizePolicy().hasHeightForWidth());
        startButton->setSizePolicy(sizePolicy1);
        startButton->setMinimumSize(QSize(55, 0));
        startButton->setMaximumSize(QSize(50, 25));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Images/Leds/circle_green.svg"), QSize(), QIcon::Normal, QIcon::Off);
        startButton->setIcon(icon1);
        startButton->setIconSize(QSize(12, 12));

        horizontalLayout->addWidget(startButton);

        stopButton = new QPushButton(tabIdentification);
        stopButton->setObjectName(QString::fromUtf8("stopButton"));
        sizePolicy1.setHeightForWidth(stopButton->sizePolicy().hasHeightForWidth());
        stopButton->setSizePolicy(sizePolicy1);
        stopButton->setMinimumSize(QSize(55, 0));
        stopButton->setMaximumSize(QSize(50, 25));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Images/Leds/circle_red.svg"), QSize(), QIcon::Normal, QIcon::Off);
        stopButton->setIcon(icon2);
        stopButton->setIconSize(QSize(12, 12));

        horizontalLayout->addWidget(stopButton);

        saveButton = new QPushButton(tabIdentification);
        saveButton->setObjectName(QString::fromUtf8("saveButton"));
        sizePolicy1.setHeightForWidth(saveButton->sizePolicy().hasHeightForWidth());
        saveButton->setSizePolicy(sizePolicy1);
        saveButton->setMinimumSize(QSize(55, 0));
        saveButton->setMaximumSize(QSize(60, 25));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/Images/salvar.png"), QSize(), QIcon::Normal, QIcon::Off);
        saveButton->setIcon(icon3);
        saveButton->setIconSize(QSize(12, 12));

        horizontalLayout->addWidget(saveButton);

        robotID = new QSpinBox(tabIdentification);
        robotID->setObjectName(QString::fromUtf8("robotID"));
        sizePolicy1.setHeightForWidth(robotID->sizePolicy().hasHeightForWidth());
        robotID->setSizePolicy(sizePolicy1);
        robotID->setMinimumSize(QSize(105, 25));
        robotID->setMaximumSize(QSize(125, 25));
        robotID->setLayoutDirection(Qt::LeftToRight);
        robotID->setAlignment(Qt::AlignCenter);
        robotID->setMaximum(11);

        horizontalLayout->addWidget(robotID);

        robotColor = new QComboBox(tabIdentification);
        robotColor->setObjectName(QString::fromUtf8("robotColor"));
        sizePolicy1.setHeightForWidth(robotColor->sizePolicy().hasHeightForWidth());
        robotColor->setSizePolicy(sizePolicy1);
        robotColor->setMaximumSize(QSize(120, 25));
        robotColor->setFrame(true);

        horizontalLayout->addWidget(robotColor);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        groupMatlab = new QGroupBox(tabIdentification);
        groupMatlab->setObjectName(QString::fromUtf8("groupMatlab"));
        verticalLayout_4 = new QVBoxLayout(groupMatlab);
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setContentsMargins(11, 11, 11, 11);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        createModel = new QPushButton(groupMatlab);
        createModel->setObjectName(QString::fromUtf8("createModel"));
        QSizePolicy sizePolicy2(QSizePolicy::Maximum, QSizePolicy::Maximum);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(createModel->sizePolicy().hasHeightForWidth());
        createModel->setSizePolicy(sizePolicy2);
        createModel->setMinimumSize(QSize(150, 25));
        createModel->setMaximumSize(QSize(150, 25));
        createModel->setCursor(QCursor(Qt::ArrowCursor));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/Images/plotter.png"), QSize(), QIcon::Normal, QIcon::Off);
        createModel->setIcon(icon4);
        createModel->setCheckable(false);
        createModel->setChecked(false);
        createModel->setAutoDefault(false);
        createModel->setFlat(false);

        verticalLayout_4->addWidget(createModel);

        modelARMAX = new QRadioButton(groupMatlab);
        modelARMAX->setObjectName(QString::fromUtf8("modelARMAX"));
        sizePolicy2.setHeightForWidth(modelARMAX->sizePolicy().hasHeightForWidth());
        modelARMAX->setSizePolicy(sizePolicy2);
        modelARMAX->setMinimumSize(QSize(150, 25));
        modelARMAX->setMaximumSize(QSize(150, 25));

        verticalLayout_4->addWidget(modelARMAX);

        modelTransferFunction = new QRadioButton(groupMatlab);
        modelTransferFunction->setObjectName(QString::fromUtf8("modelTransferFunction"));
        sizePolicy2.setHeightForWidth(modelTransferFunction->sizePolicy().hasHeightForWidth());
        modelTransferFunction->setSizePolicy(sizePolicy2);
        modelTransferFunction->setMinimumSize(QSize(150, 25));
        modelTransferFunction->setMaximumSize(QSize(150, 25));

        verticalLayout_4->addWidget(modelTransferFunction);

        modelStateSpace = new QRadioButton(groupMatlab);
        modelStateSpace->setObjectName(QString::fromUtf8("modelStateSpace"));
        sizePolicy2.setHeightForWidth(modelStateSpace->sizePolicy().hasHeightForWidth());
        modelStateSpace->setSizePolicy(sizePolicy2);
        modelStateSpace->setMinimumSize(QSize(150, 25));
        modelStateSpace->setMaximumSize(QSize(150, 25));

        verticalLayout_4->addWidget(modelStateSpace);


        gridLayout->addWidget(groupMatlab, 3, 1, 1, 1);

        fieldImage = new QLabel(tabIdentification);
        fieldImage->setObjectName(QString::fromUtf8("fieldImage"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(fieldImage->sizePolicy().hasHeightForWidth());
        fieldImage->setSizePolicy(sizePolicy3);
        fieldImage->setMinimumSize(QSize(200, 200));
        fieldImage->setMaximumSize(QSize(1200, 601));
        fieldImage->setFrameShape(QFrame::StyledPanel);
        fieldImage->setFrameShadow(QFrame::Raised);
        fieldImage->setLineWidth(0);
        fieldImage->setMidLineWidth(0);
        fieldImage->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(fieldImage, 1, 0, 2, 1);

        layoutGraphs = new QHBoxLayout();
        layoutGraphs->setSpacing(0);
        layoutGraphs->setObjectName(QString::fromUtf8("layoutGraphs"));

        gridLayout->addLayout(layoutGraphs, 3, 0, 1, 1);

        toolSignals = new QToolBox(tabIdentification);
        toolSignals->setObjectName(QString::fromUtf8("toolSignals"));
        toolSignals->setEnabled(true);
        QSizePolicy sizePolicy4(QSizePolicy::Minimum, QSizePolicy::Preferred);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(toolSignals->sizePolicy().hasHeightForWidth());
        toolSignals->setSizePolicy(sizePolicy4);
        toolSignals->setMaximumSize(QSize(200, 300));
        toolSignals->setFrameShape(QFrame::StyledPanel);
        toolSignals->setFrameShadow(QFrame::Plain);
        toolSignals->setLineWidth(1);
        toolSignals->setMidLineWidth(0);
        pageSignals = new QWidget();
        pageSignals->setObjectName(QString::fromUtf8("pageSignals"));
        pageSignals->setGeometry(QRect(0, 0, 172, 141));
        formLayout_4 = new QFormLayout(pageSignals);
        formLayout_4->setSpacing(6);
        formLayout_4->setContentsMargins(11, 11, 11, 11);
        formLayout_4->setObjectName(QString::fromUtf8("formLayout_4"));
        formLayout_4->setFormAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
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

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        signalOther = new QRadioButton(pageSignals);
        signalOther->setObjectName(QString::fromUtf8("signalOther"));

        horizontalLayout_2->addWidget(signalOther);

        defineSignal = new QPushButton(pageSignals);
        defineSignal->setObjectName(QString::fromUtf8("defineSignal"));
        QSizePolicy sizePolicy5(QSizePolicy::Minimum, QSizePolicy::Minimum);
        sizePolicy5.setHorizontalStretch(0);
        sizePolicy5.setVerticalStretch(0);
        sizePolicy5.setHeightForWidth(defineSignal->sizePolicy().hasHeightForWidth());
        defineSignal->setSizePolicy(sizePolicy5);
        defineSignal->setMaximumSize(QSize(70, 25));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/Images/configuracoes.png"), QSize(), QIcon::Normal, QIcon::Off);
        defineSignal->setIcon(icon5);

        horizontalLayout_2->addWidget(defineSignal);


        formLayout_4->setLayout(2, QFormLayout::SpanningRole, horizontalLayout_2);

        toolSignals->addItem(pageSignals, QString::fromUtf8("Signals"));
        pagePRBSParameters = new QWidget();
        pagePRBSParameters->setObjectName(QString::fromUtf8("pagePRBSParameters"));
        pagePRBSParameters->setGeometry(QRect(0, 0, 194, 141));
        formLayout_3 = new QFormLayout(pagePRBSParameters);
        formLayout_3->setSpacing(6);
        formLayout_3->setContentsMargins(11, 11, 11, 11);
        formLayout_3->setObjectName(QString::fromUtf8("formLayout_3"));
        formLayout_3->setFormAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        formLayout_3->setHorizontalSpacing(2);
        formLayout_3->setVerticalSpacing(2);
        formLayout_3->setContentsMargins(1, 1, 1, 1);
        label_6 = new QLabel(pagePRBSParameters);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setMaximumSize(QSize(100, 40));
        label_6->setScaledContents(false);

        formLayout_3->setWidget(0, QFormLayout::LabelRole, label_6);

        PRBSlinearAmplitudeBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSlinearAmplitudeBox->setObjectName(QString::fromUtf8("PRBSlinearAmplitudeBox"));
        PRBSlinearAmplitudeBox->setMaximumSize(QSize(90, 25));
        PRBSlinearAmplitudeBox->setDecimals(1);
        PRBSlinearAmplitudeBox->setMinimum(-100.000000000000000);
        PRBSlinearAmplitudeBox->setMaximum(100.000000000000000);
        PRBSlinearAmplitudeBox->setSingleStep(0.100000000000000);
        PRBSlinearAmplitudeBox->setValue(1.000000000000000);

        formLayout_3->setWidget(0, QFormLayout::FieldRole, PRBSlinearAmplitudeBox);

        label_7 = new QLabel(pagePRBSParameters);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setMaximumSize(QSize(100, 25));
        label_7->setScaledContents(true);

        formLayout_3->setWidget(2, QFormLayout::LabelRole, label_7);

        PRBSbaseValueBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSbaseValueBox->setObjectName(QString::fromUtf8("PRBSbaseValueBox"));
        PRBSbaseValueBox->setMaximumSize(QSize(90, 25));
        PRBSbaseValueBox->setDecimals(1);
        PRBSbaseValueBox->setMinimum(-100.000000000000000);
        PRBSbaseValueBox->setMaximum(100.000000000000000);
        PRBSbaseValueBox->setSingleStep(0.100000000000000);

        formLayout_3->setWidget(2, QFormLayout::FieldRole, PRBSbaseValueBox);

        label_8 = new QLabel(pagePRBSParameters);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setMaximumSize(QSize(100, 25));

        formLayout_3->setWidget(3, QFormLayout::LabelRole, label_8);

        PRBSswitchingTimeBox = new QSpinBox(pagePRBSParameters);
        PRBSswitchingTimeBox->setObjectName(QString::fromUtf8("PRBSswitchingTimeBox"));
        PRBSswitchingTimeBox->setMaximumSize(QSize(90, 25));
        PRBSswitchingTimeBox->setMinimum(0);
        PRBSswitchingTimeBox->setMaximum(500);
        PRBSswitchingTimeBox->setValue(100);
        PRBSswitchingTimeBox->setDisplayIntegerBase(10);

        formLayout_3->setWidget(3, QFormLayout::FieldRole, PRBSswitchingTimeBox);

        label_9 = new QLabel(pagePRBSParameters);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setMaximumSize(QSize(100, 40));

        formLayout_3->setWidget(1, QFormLayout::LabelRole, label_9);

        PRBSangularAmplitudeBox = new QDoubleSpinBox(pagePRBSParameters);
        PRBSangularAmplitudeBox->setObjectName(QString::fromUtf8("PRBSangularAmplitudeBox"));
        PRBSangularAmplitudeBox->setMaximumSize(QSize(90, 25));
        PRBSangularAmplitudeBox->setDecimals(1);
        PRBSangularAmplitudeBox->setMinimum(-100.000000000000000);
        PRBSangularAmplitudeBox->setMaximum(100.000000000000000);
        PRBSangularAmplitudeBox->setSingleStep(0.100000000000000);
        PRBSangularAmplitudeBox->setValue(1.000000000000000);

        formLayout_3->setWidget(1, QFormLayout::FieldRole, PRBSangularAmplitudeBox);

        toolSignals->addItem(pagePRBSParameters, QString::fromUtf8("PRBS Parameters"));
        pageStepParameter = new QWidget();
        pageStepParameter->setObjectName(QString::fromUtf8("pageStepParameter"));
        pageStepParameter->setEnabled(true);
        pageStepParameter->setGeometry(QRect(0, 0, 174, 192));
        formLayout_5 = new QFormLayout(pageStepParameter);
        formLayout_5->setSpacing(6);
        formLayout_5->setContentsMargins(11, 11, 11, 11);
        formLayout_5->setObjectName(QString::fromUtf8("formLayout_5"));
        formLayout_5->setHorizontalSpacing(2);
        formLayout_5->setVerticalSpacing(2);
        formLayout_5->setContentsMargins(1, 1, 1, 1);
        label_10 = new QLabel(pageStepParameter);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setMaximumSize(QSize(100, 40));
        QFont font;
        font.setPointSize(11);
        label_10->setFont(font);

        formLayout_5->setWidget(0, QFormLayout::LabelRole, label_10);

        STEPlinearAmplitudeBox = new QDoubleSpinBox(pageStepParameter);
        STEPlinearAmplitudeBox->setObjectName(QString::fromUtf8("STEPlinearAmplitudeBox"));
        STEPlinearAmplitudeBox->setMaximumSize(QSize(90, 25));
        STEPlinearAmplitudeBox->setDecimals(1);
        STEPlinearAmplitudeBox->setMinimum(-100.000000000000000);
        STEPlinearAmplitudeBox->setMaximum(100.000000000000000);
        STEPlinearAmplitudeBox->setSingleStep(0.100000000000000);

        formLayout_5->setWidget(0, QFormLayout::FieldRole, STEPlinearAmplitudeBox);

        label_11 = new QLabel(pageStepParameter);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setMaximumSize(QSize(100, 40));
        label_11->setFont(font);

        formLayout_5->setWidget(1, QFormLayout::LabelRole, label_11);

        STEPangularAmplitudeBox = new QDoubleSpinBox(pageStepParameter);
        STEPangularAmplitudeBox->setObjectName(QString::fromUtf8("STEPangularAmplitudeBox"));
        STEPangularAmplitudeBox->setMaximumSize(QSize(90, 25));
        STEPangularAmplitudeBox->setDecimals(1);
        STEPangularAmplitudeBox->setMinimum(-100.000000000000000);
        STEPangularAmplitudeBox->setMaximum(100.000000000000000);
        STEPangularAmplitudeBox->setSingleStep(0.100000000000000);

        formLayout_5->setWidget(1, QFormLayout::FieldRole, STEPangularAmplitudeBox);

        label_12 = new QLabel(pageStepParameter);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setMaximumSize(QSize(100, 25));
        label_12->setFont(font);

        formLayout_5->setWidget(2, QFormLayout::LabelRole, label_12);

        STEPriseInstantBox = new QSpinBox(pageStepParameter);
        STEPriseInstantBox->setObjectName(QString::fromUtf8("STEPriseInstantBox"));
        STEPriseInstantBox->setMaximumSize(QSize(90, 25));
        STEPriseInstantBox->setMaximum(1000);

        formLayout_5->setWidget(2, QFormLayout::FieldRole, STEPriseInstantBox);

        label_13 = new QLabel(pageStepParameter);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setMaximumSize(QSize(100, 40));
        label_13->setFont(font);

        formLayout_5->setWidget(3, QFormLayout::LabelRole, label_13);

        STEPmaximumTimeBox = new QSpinBox(pageStepParameter);
        STEPmaximumTimeBox->setObjectName(QString::fromUtf8("STEPmaximumTimeBox"));
        STEPmaximumTimeBox->setMaximumSize(QSize(90, 25));
        STEPmaximumTimeBox->setMinimum(1);
        STEPmaximumTimeBox->setMaximum(10);

        formLayout_5->setWidget(3, QFormLayout::FieldRole, STEPmaximumTimeBox);

        labelTminX = new QLabel(pageStepParameter);
        labelTminX->setObjectName(QString::fromUtf8("labelTminX"));
        labelTminX->setMaximumSize(QSize(100, 25));
        labelTminX->setFont(font);

        formLayout_5->setWidget(4, QFormLayout::LabelRole, labelTminX);

        labelTminY = new QLabel(pageStepParameter);
        labelTminY->setObjectName(QString::fromUtf8("labelTminY"));
        labelTminY->setMaximumSize(QSize(100, 25));
        labelTminY->setFont(font);

        formLayout_5->setWidget(5, QFormLayout::LabelRole, labelTminY);

        labelTminW = new QLabel(pageStepParameter);
        labelTminW->setObjectName(QString::fromUtf8("labelTminW"));
        labelTminW->setMaximumSize(QSize(100, 25));
        labelTminW->setFont(font);

        formLayout_5->setWidget(6, QFormLayout::LabelRole, labelTminW);

        labelTminXValue = new QLabel(pageStepParameter);
        labelTminXValue->setObjectName(QString::fromUtf8("labelTminXValue"));
        labelTminXValue->setMaximumSize(QSize(100, 25));

        formLayout_5->setWidget(4, QFormLayout::FieldRole, labelTminXValue);

        labelTminYValue = new QLabel(pageStepParameter);
        labelTminYValue->setObjectName(QString::fromUtf8("labelTminYValue"));
        labelTminYValue->setMaximumSize(QSize(100, 25));

        formLayout_5->setWidget(5, QFormLayout::FieldRole, labelTminYValue);

        labelTminWValue = new QLabel(pageStepParameter);
        labelTminWValue->setObjectName(QString::fromUtf8("labelTminWValue"));
        labelTminWValue->setMaximumSize(QSize(100, 25));

        formLayout_5->setWidget(6, QFormLayout::FieldRole, labelTminWValue);

        toolSignals->addItem(pageStepParameter, QString::fromUtf8("Step Parameters"));

        gridLayout->addWidget(toolSignals, 1, 1, 1, 1);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setSpacing(6);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        labelStatusImage = new QLabel(tabIdentification);
        labelStatusImage->setObjectName(QString::fromUtf8("labelStatusImage"));
        labelStatusImage->setMaximumSize(QSize(25, 25));
        labelStatusImage->setPixmap(QPixmap(QString::fromUtf8(":/Images/Leds/square_green.svg")));

        horizontalLayout_9->addWidget(labelStatusImage);

        labelStatusIdent = new QLabel(tabIdentification);
        labelStatusIdent->setObjectName(QString::fromUtf8("labelStatusIdent"));
        labelStatusIdent->setMaximumSize(QSize(150, 16777215));

        horizontalLayout_9->addWidget(labelStatusIdent);


        gridLayout->addLayout(horizontalLayout_9, 0, 1, 1, 1);

        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/Images/Ident.png"), QSize(), QIcon::Normal, QIcon::Off);
        tabs->addTab(tabIdentification, icon6, QString());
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
        QSizePolicy sizePolicy6(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy6.setHorizontalStretch(0);
        sizePolicy6.setVerticalStretch(0);
        sizePolicy6.setHeightForWidth(connectRadio->sizePolicy().hasHeightForWidth());
        connectRadio->setSizePolicy(sizePolicy6);
        connectRadio->setMinimumSize(QSize(100, 25));
        connectRadio->setMaximumSize(QSize(120, 25));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/Images/connect.png"), QSize(), QIcon::Normal, QIcon::Off);
        connectRadio->setIcon(icon7);

        horizontalLayout_5->addWidget(connectRadio);

        refreshPort = new QPushButton(groupRadio);
        refreshPort->setObjectName(QString::fromUtf8("refreshPort"));
        QSizePolicy sizePolicy7(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy7.setHorizontalStretch(0);
        sizePolicy7.setVerticalStretch(0);
        sizePolicy7.setHeightForWidth(refreshPort->sizePolicy().hasHeightForWidth());
        refreshPort->setSizePolicy(sizePolicy7);
        refreshPort->setMinimumSize(QSize(120, 25));
        refreshPort->setMaximumSize(QSize(150, 25));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/Images/refresh.png"), QSize(), QIcon::Normal, QIcon::Off);
        refreshPort->setIcon(icon8);

        horizontalLayout_5->addWidget(refreshPort);


        verticalLayout_5->addLayout(horizontalLayout_5);


        formLayout->setWidget(0, QFormLayout::LabelRole, groupRadio);

        groupRadioPacket = new QGroupBox(tabConfiguration);
        groupRadioPacket->setObjectName(QString::fromUtf8("groupRadioPacket"));
        sizePolicy1.setHeightForWidth(groupRadioPacket->sizePolicy().hasHeightForWidth());
        groupRadioPacket->setSizePolicy(sizePolicy1);
        groupRadioPacket->setMinimumSize(QSize(200, 150));
        groupRadioPacket->setMaximumSize(QSize(210, 100));
        verticalLayout_6 = new QVBoxLayout(groupRadioPacket);
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setContentsMargins(11, 11, 11, 11);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        robofeiPacket = new QRadioButton(groupRadioPacket);
        robofeiPacket->setObjectName(QString::fromUtf8("robofeiPacket"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/Images/RoboFEILogo.png"), QSize(), QIcon::Normal, QIcon::Off);
        robofeiPacket->setIcon(icon9);
        robofeiPacket->setChecked(true);

        verticalLayout_6->addWidget(robofeiPacket);

        sslrobocupPacket = new QRadioButton(groupRadioPacket);
        sslrobocupPacket->setObjectName(QString::fromUtf8("sslrobocupPacket"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/Images/ssl.png"), QSize(), QIcon::Normal, QIcon::Off);
        sslrobocupPacket->setIcon(icon10);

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
        connectVision->setIcon(icon7);

        verticalLayout_7->addWidget(connectVision);


        formLayout->setWidget(1, QFormLayout::LabelRole, groupNetworkConfig);

        groupOthers = new QGroupBox(tabConfiguration);
        groupOthers->setObjectName(QString::fromUtf8("groupOthers"));
        sizePolicy.setHeightForWidth(groupOthers->sizePolicy().hasHeightForWidth());
        groupOthers->setSizePolicy(sizePolicy);
        groupOthers->setMinimumSize(QSize(0, 150));
        groupOthers->setMaximumSize(QSize(210, 160));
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

        tabs->addTab(tabConfiguration, icon5, QString());

        verticalLayout->addWidget(tabs);


        verticalLayout_2->addLayout(verticalLayout);

        systemidentification->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(systemidentification);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 601, 22));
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
        createModel->setDefault(false);
        toolSignals->layout()->setSpacing(0);


        QMetaObject::connectSlotsByName(systemidentification);
    } // setupUi

    void retranslateUi(QMainWindow *systemidentification)
    {
        systemidentification->setWindowTitle(QApplication::translate("systemidentification", "RoboFEI - System Identification", nullptr));
#ifndef QT_NO_WHATSTHIS
        systemidentification->setWhatsThis(QApplication::translate("systemidentification", "This is the software used in system identification created by the RoboFEI Team.", nullptr));
#endif // QT_NO_WHATSTHIS
#ifndef QT_NO_WHATSTHIS
        startButton->setWhatsThis(QString());
#endif // QT_NO_WHATSTHIS
        startButton->setText(QApplication::translate("systemidentification", "Start", nullptr));
#ifndef QT_NO_WHATSTHIS
        stopButton->setWhatsThis(QString());
#endif // QT_NO_WHATSTHIS
        stopButton->setText(QApplication::translate("systemidentification", "Stop", nullptr));
#ifndef QT_NO_STATUSTIP
        saveButton->setStatusTip(QString());
#endif // QT_NO_STATUSTIP
#ifndef QT_NO_WHATSTHIS
        saveButton->setWhatsThis(QApplication::translate("systemidentification", "Save Latest Test", nullptr));
#endif // QT_NO_WHATSTHIS
        saveButton->setText(QApplication::translate("systemidentification", "Save", nullptr));
        robotID->setPrefix(QApplication::translate("systemidentification", "Robot ID: ", nullptr));
        groupMatlab->setTitle(QApplication::translate("systemidentification", "Matlab", nullptr));
#ifndef QT_NO_STATUSTIP
        createModel->setStatusTip(QApplication::translate("systemidentification", "To be Implemented", nullptr));
#endif // QT_NO_STATUSTIP
        createModel->setText(QApplication::translate("systemidentification", "Create Model", nullptr));
        modelARMAX->setText(QApplication::translate("systemidentification", "ARMAX", nullptr));
        modelTransferFunction->setText(QApplication::translate("systemidentification", "Transfer Function", nullptr));
        modelStateSpace->setText(QApplication::translate("systemidentification", "State Space", nullptr));
        fieldImage->setText(QApplication::translate("systemidentification", "Waiting for the first geometry packet", nullptr));
#ifndef QT_NO_STATUSTIP
        signalPRBS->setStatusTip(QApplication::translate("systemidentification", "Pseudo Random Binary Signal", nullptr));
#endif // QT_NO_STATUSTIP
#ifndef QT_NO_WHATSTHIS
        signalPRBS->setWhatsThis(QString());
#endif // QT_NO_WHATSTHIS
#ifndef QT_NO_ACCESSIBILITY
        signalPRBS->setAccessibleName(QString());
#endif // QT_NO_ACCESSIBILITY
        signalPRBS->setText(QApplication::translate("systemidentification", "PRBS", nullptr));
#ifndef QT_NO_STATUSTIP
        signalGBN->setStatusTip(QApplication::translate("systemidentification", "Generalized Binary Noise", nullptr));
#endif // QT_NO_STATUSTIP
#ifndef QT_NO_WHATSTHIS
        signalGBN->setWhatsThis(QString());
#endif // QT_NO_WHATSTHIS
#ifndef QT_NO_ACCESSIBILITY
        signalGBN->setAccessibleName(QString());
#endif // QT_NO_ACCESSIBILITY
        signalGBN->setText(QApplication::translate("systemidentification", "GBN", nullptr));
        signalStep->setText(QApplication::translate("systemidentification", "Step", nullptr));
        signalOther->setText(QApplication::translate("systemidentification", "Others", nullptr));
        defineSignal->setText(QApplication::translate("systemidentification", "Define", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pageSignals), QApplication::translate("systemidentification", "Signals", nullptr));
#ifndef QT_NO_STATUSTIP
        label_6->setStatusTip(QApplication::translate("systemidentification", "Maximum signal value.", nullptr));
#endif // QT_NO_STATUSTIP
        label_6->setText(QApplication::translate("systemidentification", "Linear\n"
"Amplitude", nullptr));
        PRBSlinearAmplitudeBox->setSuffix(QApplication::translate("systemidentification", " m/s", nullptr));
#ifndef QT_NO_STATUSTIP
        label_7->setStatusTip(QApplication::translate("systemidentification", "It's the value which the signal will oscillate upon.", nullptr));
#endif // QT_NO_STATUSTIP
        label_7->setText(QApplication::translate("systemidentification", "Offset value", nullptr));
        PRBSbaseValueBox->setPrefix(QString());
        PRBSbaseValueBox->setSuffix(QApplication::translate("systemidentification", " m/s", nullptr));
#ifndef QT_NO_STATUSTIP
        label_8->setStatusTip(QApplication::translate("systemidentification", "It's the time which the signal maintains constant.", nullptr));
#endif // QT_NO_STATUSTIP
        label_8->setText(QApplication::translate("systemidentification", "Switching time", nullptr));
        PRBSswitchingTimeBox->setSuffix(QApplication::translate("systemidentification", " ms", nullptr));
        label_9->setText(QApplication::translate("systemidentification", "Angular\n"
"Amplitude", nullptr));
        PRBSangularAmplitudeBox->setSuffix(QApplication::translate("systemidentification", " rad/s", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pagePRBSParameters), QApplication::translate("systemidentification", "PRBS Parameters", nullptr));
        label_10->setText(QApplication::translate("systemidentification", "Linear\n"
"Amplitude", nullptr));
        STEPlinearAmplitudeBox->setSuffix(QApplication::translate("systemidentification", " m/s", nullptr));
        label_11->setText(QApplication::translate("systemidentification", "Angular\n"
"Amplitude", nullptr));
        STEPangularAmplitudeBox->setSuffix(QApplication::translate("systemidentification", " rad/s", nullptr));
        label_12->setText(QApplication::translate("systemidentification", "Rise instant", nullptr));
        STEPriseInstantBox->setSuffix(QApplication::translate("systemidentification", " ms", nullptr));
        label_13->setText(QApplication::translate("systemidentification", "Maximum\n"
"time", nullptr));
        STEPmaximumTimeBox->setSuffix(QApplication::translate("systemidentification", " s", nullptr));
        labelTminX->setText(QApplication::translate("systemidentification", "Tmin X =", nullptr));
        labelTminY->setText(QApplication::translate("systemidentification", "Tmin Y =", nullptr));
        labelTminW->setText(QApplication::translate("systemidentification", "Tmin W=", nullptr));
        labelTminXValue->setText(QApplication::translate("systemidentification", "0 ms", nullptr));
        labelTminYValue->setText(QApplication::translate("systemidentification", "0 ms", nullptr));
        labelTminWValue->setText(QApplication::translate("systemidentification", "0 ms", nullptr));
        toolSignals->setItemText(toolSignals->indexOf(pageStepParameter), QApplication::translate("systemidentification", "Step Parameters", nullptr));
        labelStatusImage->setText(QString());
        labelStatusIdent->setText(QApplication::translate("systemidentification", "Status: ", nullptr));
        tabs->setTabText(tabs->indexOf(tabIdentification), QApplication::translate("systemidentification", "Identification", nullptr));
        groupRadio->setTitle(QApplication::translate("systemidentification", "Radio Configuration", nullptr));
        label_2->setText(QApplication::translate("systemidentification", "Serial Port", nullptr));
        label->setText(QApplication::translate("systemidentification", "Baud Rate", nullptr));
        connectRadio->setText(QApplication::translate("systemidentification", "Connect", nullptr));
        refreshPort->setText(QApplication::translate("systemidentification", "Refresh Port", nullptr));
        groupRadioPacket->setTitle(QApplication::translate("systemidentification", "Radio Packet Type", nullptr));
        robofeiPacket->setText(QApplication::translate("systemidentification", "RoboFEI Packet", nullptr));
#ifndef QT_NO_STATUSTIP
        sslrobocupPacket->setStatusTip(QApplication::translate("systemidentification", "To be implemented", nullptr));
#endif // QT_NO_STATUSTIP
        sslrobocupPacket->setText(QApplication::translate("systemidentification", "SSL RoboCup Packet", nullptr));
        groupNetworkConfig->setTitle(QApplication::translate("systemidentification", "Network Configuration", nullptr));
        label_3->setText(QApplication::translate("systemidentification", "Interface", nullptr));
        label_4->setText(QApplication::translate("systemidentification", "Vision IP", nullptr));
        visionIP->setText(QApplication::translate("systemidentification", "224.5.23.2", nullptr));
        label_5->setText(QApplication::translate("systemidentification", "Vision Port", nullptr));
        visionPort->setText(QApplication::translate("systemidentification", "10006", nullptr));
        connectVision->setText(QApplication::translate("systemidentification", "Connect", nullptr));
        groupOthers->setTitle(QApplication::translate("systemidentification", "Others", nullptr));
        antialiasingCheck->setText(QApplication::translate("systemidentification", "Turn on antialiasing", nullptr));
        radCampoReal->setText(QApplication::translate("systemidentification", "Using on Field ", nullptr));
        radGrSim->setText(QApplication::translate("systemidentification", "Using on grSim", nullptr));
        tabs->setTabText(tabs->indexOf(tabConfiguration), QApplication::translate("systemidentification", "Configuration", nullptr));
    } // retranslateUi

};

namespace Ui {
    class systemidentification: public Ui_systemidentification {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SYSTEMIDENTIFICATION_H
