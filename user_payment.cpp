#include "user_payment.h"
#include "ui_user_payment.h"
#include<QPushButton>

user_payment::user_payment(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::user_payment)
{
    ui->setupUi(this);
//    connect(ui->back,&QPushButton::clicked,[=](){
//        emit this->back();
//    });
}

user_payment::~user_payment()
{
    delete ui;
}

void user_payment::on_pay_clicked()
{
    pay_a dialog(this);
    dialog.exec();
}
