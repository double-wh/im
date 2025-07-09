#include "user_repair.h"
#include "ui_user_repair.h"
#include<QPushButton>
user_repair::user_repair(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::user_repair)
{
    ui->setupUi(this);
//    connect(ui->pushButton2,&QPushButton::clicked,[=](){
//        emit this->back();
//    });
}

user_repair::~user_repair()
{
    delete ui;
}

