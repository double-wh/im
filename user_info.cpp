#include "user_info.h"
#include "ui_user_info.h"

User_Info::User_Info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::User_Info)
{
    ui->setupUi(this);
}

User_Info::~User_Info()
{
    delete ui;
}
