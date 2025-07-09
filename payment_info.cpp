#include "payment_info.h"
#include "ui_payment_info.h"

Payment_info::Payment_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Payment_info)
{
    ui->setupUi(this);
}

Payment_info::~Payment_info()
{
    delete ui;
}
