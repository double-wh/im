#include "add_repair.h"
#include "ui_add_repair.h"

Add_repair::Add_repair(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Add_repair)
{
    ui->setupUi(this);
}

Add_repair::~Add_repair()
{
    delete ui;
}
