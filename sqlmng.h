#ifndef SQLMNG_H
#define SQLMNG_H

#include <QDebug>
#include <QString>
#include <QSqlDatabase>
#include <QDateTime>
#include <QSqlQuery>
#include <QSqlError>


class Sqlmng
{
public:
    Sqlmng();
    ~Sqlmng();

    static Sqlmng* instance;
    static Sqlmng* getInstance(){
        if(nullptr == instance){
            instance = new Sqlmng();
        }
        return instance;
    }

    bool initDatabase();//连接数据库

    bool login(QString username, QString password, bool* loginsuccess, int* role);//登录判断函数
    bool updateLastLogin(QString username);//更新最后登录时间

    void OpenSQLiteTableFunc();
    bool isCarNumberExists(const QString &carNumber);
    void CarParkingInfoAdd(const QString &userName, const int &type, const QString &size, const QString &carNumber);
private:
    QSqlDatabase m_db;

};

#endif // SQLMNG_H
