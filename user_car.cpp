#include "user_car.h"
#include "ui_user_car.h"
#include<QPushButton>
#include<QStandardItemModel>
user_car::user_car(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::user_car)
{
    ui->setupUi(this);
//    connect(ui->backa,&QPushButton::clicked,[=](){
//        emit this->back();
//    });

}

user_car::~user_car()
{
    delete ui;
}

void user_car::on_application_clicked()
{
    carparking_a dialog(this);
    dialog.exec();
}
