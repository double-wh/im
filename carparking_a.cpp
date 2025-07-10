#include "carparking_a.h"
#include "ui_carparking_a.h"
#include<QDebug>

carparking_a::carparking_a(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::carparking_a)
{
    ui->setupUi(this);
    connect(ui->confirm, &QPushButton::clicked, this, &carparking_a::onConfirmClicked);
}

carparking_a::~carparking_a()
{
    delete ui;
}
void carparking_a::onConfirmClicked()
{
    QString ow = ui->ownername->text().trimmed();
    QString si = ui->size->text().trimmed();

   QString nu =ui->number->text().trimmed();
   bool ch = ui->yes->isChecked() || ui->no->isChecked();
   if(ow.isEmpty()||si.isEmpty()||nu.isEmpty()||!ch){
       QMessageBox::warning(this,"提示","申请信息不全！");
       return;
   }
   qDebug() << QString("收到车位申请: 业主名=%1, 车位大小=%2, 是否需要充电桩=%3，车牌号=%4")
                   .arg(ow, si, ch ? "是" : "否",nu);
   QMessageBox::information(this, "成功", "车位申请已提交!");

       // 关闭对话框
       accept();
}
