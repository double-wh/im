
#include "manager_canshu.h"
#include "ui_manager_canshu.h"

manager_canshu::manager_canshu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::manager_canshu)
{
    ui->setupUi(this);
}

manager_canshu::~manager_canshu()
{
    delete ui;
}
