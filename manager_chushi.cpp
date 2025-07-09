#include "manager_chushi.h"
#include "ui_manager_chushi.h"

manager_chushi::manager_chushi(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::manager_chushi)
{
    ui->setupUi(this);
}

manager_chushi::~manager_chushi()
{
    delete ui;
}
