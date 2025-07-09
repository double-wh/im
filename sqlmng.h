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

    bool initDatabase();

    bool login(QString username, QString password, bool* loginsuccess, int* role);
    bool updateLastLogin(QString username);
private:
    QSqlDatabase m_db;

};

#endif // SQLMNG_H
