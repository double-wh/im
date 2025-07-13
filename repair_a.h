#ifndef REPAIR_A_H
#define REPAIR_A_H


#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include<QRadioButton>
#include <QWidget>
#include<QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include "sqlmng.h"
namespace Ui {
class repair_a;
}

class repair_a : public QDialog
{
    Q_OBJECT

public:
    explicit repair_a(QWidget *parent = nullptr);
    ~repair_a();
    bool queryUserId(const QString& username, QString& outUserId);
    bool addRepairInfo(const QString &userid, const QString &fault_type, const QString &fault_info);
private:
    Ui::repair_a *ui;

private slots:
    void onConfirmClicked();

//private:
//    QLineEdit *userid;
//    QLineEdit *fault_type;
//    QLineEdit *fault_info;

//    QPushButton *application;

};


#endif // REPAIR_A_H
