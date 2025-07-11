#ifndef SQLMGR_H
#define SQLMGR_H

#include<QtDebug>
#include<QString>
#include<QSqlDatabase>
#include<QSqlQuery>
#include<QVariantList>
#include<QSqlError>

class SqlMgr
{
public:
    SqlMgr();
    ~SqlMgr();
    bool openDB(const QString& dbPath);
    QSqlQuery getUsername(const QString & username);
    // 这里只是声明，没有函数体
    QSqlQuery query(const QString& sql);
    QSqlError lastError() const;

private:
    QSqlDatabase m_db;
};

#endif // SQLMGR_H
