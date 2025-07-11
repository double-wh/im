#include "add_car.h"
#include "ui_add_car.h"

Add_car::Add_car(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Add_car)
{
    ui->setupUi(this);
    setWindowTitle("添加车位");
}

Add_car::~Add_car()
{
    delete ui;
}
