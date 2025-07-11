#include "sqlmgr.h"
#include <QSqlError>
#include <QSqlRecord>

SqlMgr::SqlMgr()
{
    // 构造函数原来的逻辑，若有需要保留
}

SqlMgr::~SqlMgr()
{
    // 析构函数原来的逻辑，若有需要保留
}

bool SqlMgr::openDB(const QString &dbPath){
    if (QSqlDatabase::contains("yezhu")) {
           m_db = QSqlDatabase::database("yezhu");
       } else {
           m_db = QSqlDatabase::addDatabase("QSQLITE", "yezhu");
       }
       m_db.setDatabaseName(dbPath);
    if(!m_db.open()){
        qWarning()<<"Failed to open database"<<m_db.lastError().text();
        return false;
    }
    return true;
}

// 实现 query 函数
QSqlQuery SqlMgr::query(const QString& sql){
    return m_db.exec(sql);
}

// 实现 lastError 函数
QSqlError SqlMgr::lastError() const {
    return m_db.lastError();
}

// 如果还有 getUsername 函数的实现，也确保写在这里
QSqlQuery SqlMgr::getUsername(const QString & username){
    // 原来的逻辑，比如：
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM users WHERE username = :username");
    query.bindValue(":username", username);
    if (!query.exec()) {
        qWarning() << "查询用户名失败:" << query.lastError().text();
    }
    return query;
}
