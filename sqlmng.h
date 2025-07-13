#ifndef SQLMNG_H
#define SQLMNG_H

#include <QDebug>
#include <QString>
#include <QSqlDatabase>
#include <QDateTime>
#include <QSqlQuery>
#include <QSqlError>
#include <stdexcept>


class Sqlmng
{
public:
    Sqlmng(const Sqlmng&) = delete;
    Sqlmng& operator=(const Sqlmng&) = delete;
    static Sqlmng* instance();

    QSqlDatabase& database();// 添加公共方法获取数据库连接
    bool login(const QString &username, const QString &password, bool *loginsuccess, int* role);//登录判断函数
    bool updateLastLogin(QString username);//更新最后登录时间
    int getCurrentUserId() const;
    void OpenSQLiteTableFunc();
    bool isCarNumberExists(const QString &carNumber);
    void CarParkingInfoAdd(const QString &userName, const QString &type, const QString &size, const QString &carNumber);
    int getUserIdByUsername(const QString& username);

private:
    QSqlDatabase m_db;
    Sqlmng();
    ~Sqlmng();
    bool initDatabase();//初始化数据库
    static Sqlmng* m_instance;
};

#endif // SQLMNG_H
