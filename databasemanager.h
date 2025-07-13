#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QDebug>
#include <QSqlDatabase>


class DatabaseManager
{
public:
    DatabaseManager();
    ~DatabaseManager();

    //单例模式
    static DatabaseManager* instance;

    static DatabaseManager* getInstance() {
        if(nullptr == instance) {
            instance = new DatabaseManager();
        }
        return instance;
    }

    void test();

    //链接数据库
    void init();
    //登录
    bool login(QString strUsername, QString strpassword);

private:

};

#endif // DATABASEMANAGER_H
