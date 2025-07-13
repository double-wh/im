#ifndef PAY_A_H
#define PAY_A_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QRadioButton>
#include <QWidget>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include "sqlmng.h"

namespace Ui {
class pay_a;
}

class pay_a : public QDialog
{
    Q_OBJECT

public:
    explicit pay_a(QWidget *parent = nullptr);
    ~pay_a();

private:
    Ui::pay_a *ui;
    bool addPaymentRecord(const QString &state, double money);
    double getCurrentBalance(const QString &state); // 按类型获取余额
    bool validateInput(const QString &money);

private slots:
    void onPaymentClicked();
};

#endif // PAY_A_H
