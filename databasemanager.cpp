#include "databasemanager.h"
#include <QCoreApplication>

DatabaseManager* DatabaseManager::instance = nullptr;//初始化

DatabaseManager::DatabaseManager()
{

}

DatabaseManager::~DatabaseManager()
{

}

void DatabaseManager::test()
{
    qDebug() << "test";
}

void DatabaseManager::init()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");

}

bool DatabaseManager::login(QString strUsername, QString strpassword)
{

}
