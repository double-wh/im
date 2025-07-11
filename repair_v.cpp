#include "repair_v.h"
#include "ui_repair_v.h"

repair_v::repair_v(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::repair_v)
{
    ui->setupUi(this);
     connect(ui->application, &QPushButton::clicked, this, &repair_v::onConfirmClicked);
}

repair_v::~repair_v()
{
    delete ui;
}

void repair_v::onConfirmClicked(){


        QString ad = ui->advice->text().trimmed();

       bool aa = ui->radioButton->isChecked() || ui->radioButton_2->isChecked()||ui->radioButton_3->isChecked();
       bool bb = ui->radioButton_4->isChecked() || ui->radioButton_5->isChecked()||ui->radioButton_6->isChecked();
       bool cc = ui->radioButton_7->isChecked() || ui->radioButton_8->isChecked()||ui->radioButton_9->isChecked();
       if(!aa||!bb||!cc){
           QMessageBox::warning(this,"提示","请完整评价！");
           return;
       }
//       qDebug() << QString("")
//                       .arg(ow, si, ch ? "是" : "否",nu);
       QMessageBox::information(this, "成功", "评价已提交!");

           // 关闭对话框
           accept();
    }

