#include "add_people.h"
#include "ui_add_people.h"
#include <QMessageBox>
#include <QCryptographicHash> // 若用加密，需包含
#include <QSqlQuery>
#include <QSqlError>
#include<sqlmng.h>


add_people::add_people(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::add_people)

    {
        ui->setupUi(this);
        setWindowTitle("添加用户");
        ui->le_password->setEchoMode(QLineEdit::Password);
        // 设置对话框固定大小
           setFixedSize(400, 300);

           // 连接按钮信号
        connect(ui->bt_accept, &QPushButton::clicked, this, &add_people::on_bt_accept_clicked);
           connect(ui->bt_reject, &QPushButton::clicked, this, &add_people::on_bt_reject_clicked);
       }



add_people::~add_people()
{
    delete ui;
}

QString add_people::getUsername() const {
    return ui->le_username->text().trimmed();
}

QString add_people::getPassword() const {
    return ui->le_password->text().trimmed();
}

QString add_people::getTel() const {
    return ui->le_tel->text().trimmed();
}

QString add_people::getNote() const {
    return ui->le_note->text().trimmed();
}

void add_people::on_bt_accept_clicked()
{
    QString username = getUsername();
    QString password = getPassword();

    if (username.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "用户名不能为空");
        ui->le_username->setFocus();
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "密码不能为空");
        ui->le_password->setFocus();
        return;
    }

    if (password.length() < 6) {
        QMessageBox::warning(this, "输入错误", "密码长度至少为6位");
        ui->le_password->setFocus();
        return;
    }

    // 验证通过，接受对话框
    accept();
}

void add_people::on_bt_reject_clicked()
{
reject();
close();
}
