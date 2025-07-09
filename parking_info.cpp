#include "parking_info.h"
#include "ui_parking_info.h"

Parking_info::Parking_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Parking_info)
{
    ui->setupUi(this);
}

Parking_info::~Parking_info()
{
    delete ui;
}
