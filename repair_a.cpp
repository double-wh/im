#include "repair_a.h"
#include "ui_repair_a.h"

repair_a::repair_a(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::repair_a)
{
    ui->setupUi(this);
    connect(ui->application, &QPushButton::clicked, this, &repair_a::onConfirmClicked);
}

repair_a::~repair_a()
{
    delete ui;

}
void repair_a::onConfirmClicked()
{
    QString ow = ui->ownerid->text().trimmed();
    QString ty = ui->type->text().trimmed();

   QString me =ui->message->text().trimmed();

   if(ow.isEmpty()||ty.isEmpty()||me.isEmpty()){
       QMessageBox::warning(this,"提示","信息不全！");
       return;
   }
   qDebug() << QString("");

   QMessageBox::information(this, "成功", "报修信息已提交!");

       // 关闭对话框
       accept();
}
