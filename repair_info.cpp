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

void Repair_info::on_addbt_clicked()
{
    Add_repair *add=new Add_repair(this);
    add->setWindowTitle("添加");
    add->exec();
}
