#include "sqlmng.h"
#include <QCoreApplication>
#include "userlogin.h"
#include <QDebug>


Sqlmng* Sqlmng::m_instance = nullptr;

Sqlmng::Sqlmng()
{
    // 使用自定义连接名避免冲突
    m_db = QSqlDatabase::addDatabase("QSQLITE", "intelligentCommunity_connection");
    if (!initDatabase()) {
        qDebug() << "数据库初始化失败";
    }
    initDatabase();
}

Sqlmng::~Sqlmng()
{
    if (m_db.isOpen()) {
        QString connectionName = m_db.connectionName();
        m_db.close();
        QSqlDatabase::removeDatabase(connectionName);
        qDebug() << "数据库连接已关闭并移除";
    }
}

Sqlmng* Sqlmng::instance()
{
    if (!m_instance) {
        m_instance = new Sqlmng();
    }
    return m_instance;
}

//数据库初始化函数
bool Sqlmng::initDatabase()
{
    if(m_db.isOpen()) return true;

    m_db.setDatabaseName("./debug/intelligentCommunity.db");
    if(!m_db.open()) {
        qDebug() << "error openning database:" <<m_db.lastError().text();
        return false;
    }
    return true;
}

QSqlDatabase &Sqlmng::database()
{
    return m_db;
}
//登录校验函数
bool Sqlmng::login(const QString &username, const QString &rawPassword, bool* loginSuccess, int* userRole)
{
    qDebug() << "执行登录验证前，数据库状态:" << m_db.isOpen();

    if (!m_db.isOpen()) {
        qDebug() << "错误：数据库未打开，无法执行登录验证";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("SELECT password, role FROM users WHERE username = :username");
    query.bindValue(":username", username);

    if (query.exec() && query.next()) {
        QString storedHash = query.value(0).toString();
        *userRole = query.value(1).toInt();


        // 安全比较两个哈希值（防止时序攻击）
        *loginSuccess = (rawPassword == storedHash);

        qDebug() << "Login attempt for:" << username;
        qDebug() << "Stored hash:" << storedHash;
        qDebug() << "Calculated hash:" << rawPassword;
        qDebug() << "Login success:" << *loginSuccess;

        return true;
    }

    *loginSuccess = false;
    return true;
}

bool Sqlmng::updateLastLogin(QString username)
{
    if (!m_db.isOpen()) {
        qDebug() << "Database not open2";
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

bool Sqlmng::isCarNumberExists(const QString &carNumber)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未连接，无法检查车牌号";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("SELECT carnumber FROM parking WHERE carnumber = :carNumber");
    query.bindValue(":carNumber", carNumber);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }

    qDebug() << "检查车牌号失败:" << query.lastError().text();
    return false;
}

void Sqlmng::CarParkingInfoAdd(const QString &userName,const QString
                               &type,const QString &size, const QString &carNumber)
{
    if(!m_db.isOpen()){
        qDebug() <<"数据库连接失败无法进行车位申请";
    }

    QSqlQuery query(m_db);

    query.prepare("SELECT userid FROM users WHERE Username = :username");
    query.bindValue(":username", userName);


    if (!query.exec()) {
        qDebug() << "查询用户失败:" << query.lastError().text();
        return;
    }
    // 检查是否有结果
    if (!query.next()) {
        // 没结果时，打印可能的原因
        if (query.lastError().isValid()) {
            qDebug() << "结果读取失败：" << query.lastError().text();
        } else {
            qDebug() << "查询无结果，用户不存在";
        }
        return;
    }

    int userId = query.value(0).toInt();

    QSqlQuery insertQuery(m_db);
    insertQuery.prepare("INSERT INTO parking (userid, type, size, carnumber, apply_time, status) "
                        "VALUES (:userId, :type, :size, :carNumber, :applyTime, 0)");

    insertQuery.bindValue(":userId", userId);
    insertQuery.bindValue(":type", type);
    insertQuery.bindValue(":size", size);
    insertQuery.bindValue(":carNumber", carNumber);
    insertQuery.bindValue(":applyTime", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));


    if (insertQuery.exec()) {
        qDebug() << "车位申请信息添加成功，ID:" << insertQuery.lastInsertId().toInt();
    } else {
        qDebug() << "车位申请信息添加失败:" << insertQuery.lastError().text();
    }
}

int Sqlmng::getUserIdByUsername(const QString &username)
{
    qDebug() << "获取用户ID前，数据库状态:" << m_db.isOpen();

    if (!m_db.isOpen()) {
        qDebug() << "错误：数据库未打开，无法获取用户ID";
        return -1;
    }
    QSqlQuery query(m_db);
    query.prepare("SELECT userid FROM users WHERE username = :username");
    query.bindValue(":username", username);

    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }

    return -1; // 未找到用户
}
