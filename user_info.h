#ifndef USER_INFO_H
#define USER_INFO_H

#include "sqlmgr.h"
#include <QWidget>
#include<QStandardItemModel>
#include <QTableWidget>
#include <QSqlRecord>
#include <QSqlQuery>
#include<add_people.h>
namespace Ui {
class User_Info;
}

class User_Info : public QWidget
{
    Q_OBJECT

public:
    explicit User_Info(QWidget *parent = nullptr);
    ~User_Info();
void initPage(QString strCondition="");
private slots:
    void on_bt_canceluser_clicked();

    void on_bt_adduser_clicked();

    void on_le_search_textChanged(const QString &arg1);

private:
    Ui::User_Info *ui;
    QStandardItemModel m_model;


    SqlMgr m_sqlMgr;
    void initModel();
    void loadDataFromDB();
    void refreshData();
    void showEvent(QShowEvent *event);
};

#endif // USER_INFO_H
