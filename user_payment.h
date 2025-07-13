#ifndef USER_PAYMENT_H
#define USER_PAYMENT_H

#include <QMainWindow>
#include <QSqlTableModel>
#include "pay_a.h"

namespace Ui {
class user_payment;
}

class user_payment : public QMainWindow
{
    Q_OBJECT

public:
    explicit user_payment(QWidget *parent = nullptr);
    ~user_payment();

signals:
    void back();

private slots:
    void on_pay_clicked();
    void on_searchButton_clicked();

private:
    Ui::user_payment *ui;
    QSqlTableModel *paymentModel;
    void initSearchOptions();
};

#endif // USER_PAYMENT_H
