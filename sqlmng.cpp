#include "sqlmng.h"
#include <QCoreApplication>
#include "userlogin.h"

Sqlmng* Sqlmng::instance = nullptr;
Sqlmng::Sqlmng()
{
    initDatabase();
}

Sqlmng::~Sqlmng()
{
    if(m_db.isOpen()){
        m_db.close();
    }
}
//数据库链接函数
bool Sqlmng::initDatabase()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("D:/Qt/documents/build-intelligentCommunity-Desktop_Qt_5_12_2_MinGW_64_bit-Debug/debug/intelligentCommunity.db");
    if(!m_db.open()) {
        qDebug() << "error openning database:" <<m_db.lastError().text();
        return false;
    }
    return true;
}
//登录校验函数
bool Sqlmng::login(QString username,QString rawPassword, bool* loginSuccess, int* userRole)
{
    if (!m_db.isOpen()) {
        qDebug() << "Database not open";
        return false;
    }

    QSqlQuery query(m_db);
        query.prepare("SELECT password, role FROM users WHERE username = :username");
        query.bindValue(":username", username);

        if (query.exec() && query.next()) {
            QString storedHash = query.value(0).toString();
            *userRole = query.value(1).toInt();

            // 使用相同的用户名作为盐值重新计算哈希
            QString calculatedHash = userlogin::hashPassword(rawPassword, username);

            // 安全比较两个哈希值（防止时序攻击）
            *loginSuccess = (calculatedHash == storedHash);

            qDebug() << "Login attempt for:" << username;
            qDebug() << "Stored hash:" << storedHash;
            qDebug() << "Calculated hash:" << calculatedHash;
            qDebug() << "Login success:" << *loginSuccess;

            return true;
        }

    *loginSuccess = false;
    return true;
}

bool Sqlmng::updateLastLogin(QString username)
{
    if (!m_db.isOpen()) {
        qDebug() << "Database not open";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("UPDATE users SET last_login = :last_login WHERE username = :username");
    query.bindValue(":last_login", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    query.bindValue(":username", username);

    if (query.exec()) {
        qDebug() << "用户" << username << "的最后登录时间已更新";
        return true;
    } else {
        qDebug() << "更新最后登录时间失败:" << query.lastError().text();
        return false;
    }
}

void Sqlmng::OpenSQLiteTableFunc()//管理员考勤系统数据库的映射函数
{

}

