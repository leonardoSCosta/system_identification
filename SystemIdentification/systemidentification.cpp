#include "systemidentification.h"
#include "ui_systemidentification.h"

systemidentification::systemidentification(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::systemidentification)
{
    ui->setupUi(this);
}

systemidentification::~systemidentification()
{
    delete ui;
}
