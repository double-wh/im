#include "add_users.h"
#include "ui_add_users.h"
#include <QMessageBox>
#include "userlogin.h"
#include "wuyemanagerwindow.h"

add_users::add_users(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::add_users)
{
    ui->setupUi(this);

    roleMap["业主用户"] = 0;
    roleMap["员工"] = 1;
    roleMap["管理员"] = 2;
    ui->comboBox_role->addItem("请选择用户身份", "");
    ui->comboBox_role->addItem("业主用户", "业主用户");
    ui->comboBox_role->addItem("员工", "员工");
    ui->comboBox_role->addItem("管理员", "管理员");
}

add_users::~add_users()
{
    delete ui;
}

void add_users::on_pushButton_yes_clicked()
{
    QString username = ui->lineEdit_username->text().trimmed();
    QString password = ui->lineEdit_password->text().trimmed();
    QString tel = ui->lineEdit_tel->text().trimmed();
    QString position = ui->lineEdit_poision->text().trimmed();

    QString role = ui->comboBox_role->currentData().toString();

    if (username.isEmpty())
    {
        QMessageBox::warning(this, "无效", "用户名不能为空");
        return;
    }

    if (password.isEmpty())
    {
        QMessageBox::warning(this, "无效", "密码不能为空");
        return;
    }
    if (role.isEmpty()) {
        QMessageBox::warning(this, "无效", "请选择用户角色");
        return;
    }

    // 验证角色是否合法（可选）
    if (!roleMap.contains(role)) {
        QMessageBox::warning(this, "无效", "角色无效");
        return;
    }

    // 发出信号通知主窗口
    emit userDataReady(username, password, roleMap[role], tel, position);

    // 关闭对话框
    accept();
}
