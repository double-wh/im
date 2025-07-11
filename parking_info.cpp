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

void Parking_info::on_pushButton_add_clicked()
{


    Add_car *add_che=new Add_car(this);
    add_che->setWindowTitle("添加");
    add_che->exec();

}
