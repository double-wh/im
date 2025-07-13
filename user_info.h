/*
#ifndef USER_INFO_H
#define USER_INFO_H

#include <QWidget>
#include <QStandardItemModel>
#include <QTableWidget>
#include <QSqlRecord>
#include <QSqlQuery>
#include "add_people.h"
#include "sqlmng.h"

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
    void refreshData();
    void on_bt_search_clicked();
    void on_bt_reset_clicked();
protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::User_Info *ui;
    QStandardItemModel m_model;
    Sqlmng* m_sqlmng;

    void initModel();
    void loadDataFromDB(const QString& filter = "");
    bool addUserToDatabase(const QString &username, const QString &password,
                           const QString &tel, const QString &note);
    bool deleteUserFromDatabase(const QString &userid);
    QString buildSearchFilter() const;
};

#endif // USER_INFO_H
*/
#ifndef USER_INFO_H
#define USER_INFO_H

#include <QWidget>
#include <QStandardItemModel>
#include <QTableWidget>
#include <QSqlRecord>
#include <QSqlQuery>
#include "add_people.h"
#include "sqlmng.h"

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
    void refreshData();
    void on_bt_search_clicked();
    void on_bt_reset_clicked();
    void on_bt_edit_clicked(); // 新增修改按钮槽函数

protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::User_Info *ui;
    QStandardItemModel m_model;
    Sqlmng* m_sqlmng;
    bool m_editing; // 标记是否处于编辑模式
    int m_editRow;  // 当前编辑的行号

    void initModel();
    void loadDataFromDB(const QString& filter = "");
    bool addUserToDatabase(const QString &username, const QString &password,
                           const QString &tel, const QString &note);
    bool deleteUserFromDatabase(const QString &userid);
    bool updateUserInDatabase(const QString &userid, const QString &username,
                             const QString &password, const QString &tel,
                             const QString &note, const QString &position);
    QString buildSearchFilter() const;

    void setRowEditable(int row, bool editable); // 设置行可编辑状态
};

#endif // USER_INFO_H
