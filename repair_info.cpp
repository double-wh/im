#include "repair_info.h"
#include "ui_repair_info.h"

Repair_info::Repair_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Repair_info)
{
    ui->setupUi(this);
}

Repair_info::~Repair_info()
{
    delete ui;
}
