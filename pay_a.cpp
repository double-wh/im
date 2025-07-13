#include "pay_a.h"
#include "ui_pay_a.h"
#include <QDateTime>
#include <QDoubleValidator>
#include <QDebug>
#include <userlogin.h>

pay_a::pay_a(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::pay_a)
{
    ui->setupUi(this);

    // 设置默认选中第一项"水费"
    ui->item->setCurrentIndex(0);

    // 设置金额输入框的验证器，限制只能输入数字和两位小数
    ui->money->setValidator(new QDoubleValidator(0, 10000, 2, this));

    // 设置金额输入框的占位文本
    ui->money->setPlaceholderText("请输入金额");

    // 连接所有支付按钮
    connect(ui->wx, &QPushButton::clicked, this, &pay_a::onPaymentClicked);
    connect(ui->zfb, &QPushButton::clicked, this, &pay_a::onPaymentClicked);
    connect(ui->zgyl, &QPushButton::clicked, this, &pay_a::onPaymentClicked);
}

pay_a::~pay_a()
{
    delete ui;
}

bool pay_a::validateInput(const QString &money)
{
    // 不再需要检查state是否为空，因为ComboBox总有选中项
    if(money.isEmpty()){
        QMessageBox::warning(this, "提示", "请输入缴费金额！");
        return false;
    }

    bool ok;
    double paymentAmount = money.toDouble(&ok);
    if (!ok || paymentAmount <= 0) {
        QMessageBox::warning(this, "错误", "请输入有效的正数金额");
        return false;
    }
    return true;
}

double pay_a::getCurrentBalance(const QString &state)
{
    Sqlmng* sqlManager = Sqlmng::instance();
    QSqlDatabase db = sqlManager->database();
    QSqlQuery query(db);



    query.prepare("SELECT balance FROM payment "
                  "WHERE userid = :userid AND state = :state "
                  "ORDER BY pay_time DESC LIMIT 1");
    query.bindValue(":state", state);


    if (query.exec() && query.next()) {
        return query.value(0).toDouble();
    }
    return 0.0;
}

bool pay_a::addPaymentRecord(const QString &state, double money)
{
    Sqlmng* sqlManager = Sqlmng::instance();
    QSqlDatabase db = sqlManager->database();
    db.transaction();
    // 检查数据库是否打开，如果未打开则尝试重新打开
    if (!db.isOpen()) {
        if (!db.open()) {
            qDebug() << "Failed to open database:" << db.lastError().text();
            return false;
        }
    }

    try {
        // 计算该类型新余额
        double currentBalance = getCurrentBalance(state);
        double newBalance = currentBalance + money;

        // 获取当前登录用户ID
        int userId = getCurrentUserId();
        if (userId != -1) {
            // 使用用户ID进行操作
            qDebug() << "当前用户ID:" << userId;
        } else {
            qDebug() << "没有当前登录用户";
        }
        // 准备插入数据
        QSqlQuery query(db);
        query.prepare("INSERT INTO payment (userid, state, money, balance, pay_time) "
                      "VALUES (:userid, :state, :money, :balance, :pay_time)");
        query.bindValue(":userid", userId);
        query.bindValue(":state", state);
        query.bindValue(":money", money);
        query.bindValue(":balance", newBalance);
        query.bindValue(":pay_time", QDateTime::currentDateTime());

        if (!query.exec()) {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        db.commit();
        return true;
    } catch (const std::exception &e) {
        db.rollback();
        qDebug() << "数据库操作失败:" << e.what();
        return false;
    }
}

void pay_a::onPaymentClicked()
{
    // 从ComboBox获取当前选中的缴费类型
    QString state = ui->item->currentText().trimmed();
    QString moneyStr = ui->money->text().trimmed();

    if (!validateInput(moneyStr)) {
        return;
    }

    double money = moneyStr.toDouble();
    if (addPaymentRecord(state, money)) {
        double newBalance = getCurrentBalance(state);
        QMessageBox::information(this, "缴费成功",
                                 QString("缴费类型: %1\n"
                                         "本次金额: %2元\n"
                                         "当前余额: %3元")
                                 .arg(state)
                                 .arg(money, 0, 'f', 2)
                                 .arg(newBalance, 0, 'f', 2));
        accept();
    } else {
        QMessageBox::critical(this, "错误", "缴费记录保存失败！");
    }
}
