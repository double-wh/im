#include "pay_a.h"
#include "ui_pay_a.h"

pay_a::pay_a(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::pay_a)
{
    ui->setupUi(this);
     connect(ui->wx, &QPushButton::clicked, this, &pay_a::onConfirmClicked);
      connect(ui->zfb, &QPushButton::clicked, this, &pay_a::onConfirmClicked);
       connect(ui->zgyl, &QPushButton::clicked, this, &pay_a::onConfirmClicked);
}

pay_a::~pay_a()
{
    delete ui;
}
void pay_a::onConfirmClicked()
{
    QString it = ui->item->text().trimmed();
    QString mo = ui->money->text().trimmed();



   if(it.isEmpty()||mo.isEmpty()){
       QMessageBox::warning(this,"提示","信息不全！");
       return;
   }
   qDebug() << QString("");

   QMessageBox::information(this, "成功", "缴费成功!");

       // 关闭对话框
       accept();
}
