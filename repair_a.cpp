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


static QSqlDatabase& getDatabaseConnection()
{
    static Sqlmng* dbManager = Sqlmng::instance();
    return dbManager->database();
}

// 1. 先实现「查询用户 ID」函数
bool repair_a::queryUserId(const QString& username, QString& outUserId) {
    QSqlDatabase db = getDatabaseConnection();
    QSqlQuery query(db);
    query.prepare("SELECT userid FROM users WHERE username = :username");
    query.bindValue(":username", username);

    if (!query.exec()) {
        qDebug() << "查询用户ID错误：" << query.lastError().text();
        QMessageBox::critical(nullptr, "错误", "查询用户信息失败！");
        return false; // 查询失败
    }

    if (!query.next()) {
        QMessageBox::warning(nullptr, "提示", "无业主信息");
        return false; // 无用户
    }

    outUserId = query.value(0).toString();
    return true; // 查询成功
}

// 2. 再实现「插入报修单」函数（纯插入，不做查询）
bool repair_a::addRepairInfo(const QString& userid, const QString& fault_type, const QString& fault_info) {
    QSqlDatabase db = getDatabaseConnection();
    QSqlQuery query(db);
    query.prepare("INSERT INTO repair (userid, fault_type, fault_info) VALUES (:userid, :fault_type, :fault_info)");
    query.bindValue(":userid", userid);
    query.bindValue(":fault_type", fault_type);
    query.bindValue(":fault_info", fault_info);

    if (!query.exec()) {
        qDebug() << "插入报修单失败：" << query.lastError().text();
        QMessageBox::critical(this, "错误", "提交报修信息失败！");
        return false;
    }
    return true; // 插入成功
}

// 3. 「提交按钮」点击逻辑（串联查询 + 插入）
void repair_a::onConfirmClicked() {
    // 获取界面输入
    QString username = ui->userid->text().trimmed();
    QString fault_type =ui->fault_type->text().trimmed();
    QString fault_info =ui->fault_info->text().trimmed();

    // 校验空输入
    if (username.isEmpty() || fault_type.isEmpty() || fault_info.isEmpty()) {
        QMessageBox::warning(this, "提示", "信息不全！");
        return;
    }

    // 先查用户 ID
    QString userid;
    if (!queryUserId(username, userid)) {
        return; // 查询失败或无用户，直接返回
    }

    // 再提交报修单
    if (addRepairInfo(userid, fault_type, fault_info)) {
        QMessageBox::information(this, "成功", "故障报修信息已提交！");
        accept(); // 返回上一级
    } else {
        QMessageBox::critical(this, "失败", "提交报修信息时出错！");
    }
}
