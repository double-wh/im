#include "userlogin.h"
#include "ui_userlogin.h"
#include <QDebug>

const QString userlogin::FIXED_SALT = "aaa";

static int g_currentUserId = -1;
static userlogin* g_loginInstance = nullptr;

userlogin::userlogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::userlogin)
{
    ui->setupUi(this);
    connect(ui->pushButton_esc, &QPushButton::clicked, this, &userlogin::close);
    sqlManager = Sqlmng::instance();
    currentUserId = -1;

    g_loginInstance = this;
}

userlogin::~userlogin()
{
    delete ui;
    if (g_loginInstance == this) {
        g_loginInstance = nullptr;
    }
}


// 获取当前用户ID
int userlogin::getCurrentUserId() const
{
    return currentUserId;
}

// 重置当前用户ID
void userlogin::resetCurrentUserId()
{
    currentUserId = -1;
    g_currentUserId = -1;
}

// 获取当前用户角色字符串
QString userlogin::getCurrentUserRoleStr() const
{
    return currentUserRoleStr;
}

// 获取当前用户角色
int userlogin::getCurrentUserRole() const
{
    return currentUserRole;
}

QString userlogin::hashPassword(const QString& password)
{
    qDebug() << "==== 进入 hashPassword 函数 ===";
    qDebug() << "输入的明文密码:" << password;
    qDebug() << "密码长度:" << password.length();
    qDebug() << "使用的盐值:" << FIXED_SALT;
    qDebug() << "盐值长度:" << FIXED_SALT.length();

    // 检查密码中是否包含不可见字符
    for (int i = 0; i < password.length(); i++) {
        QChar c = password[i];
        qDebug() << "字符" << i << ": U+" << QString::number(c.unicode(), 16)
                 << "(" << c << ")" << (c.isSpace() ? "[空格]" : "");
    }

    QString saltedPassword = password + FIXED_SALT;
    qDebug() << "加盐后的字符串:" << saltedPassword;

    QByteArray byteArray = saltedPassword.toUtf8();
    qDebug() << "转换为 UTF-8 后的字节数组长度:" << byteArray.length();

    QByteArray hash = QCryptographicHash::hash(
                byteArray,
                QCryptographicHash::Sha256
                );

    QString hexHash = hash.toHex();
    qDebug() << "生成的哈希值:" << hexHash;
    qDebug() << "哈希值长度:" << hexHash.length();
    qDebug() << "==== 离开 hashPassword 函数 ===";

    return hexHash;
}

QString userlogin::getCurrentTime()
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
}

QString userlogin::getCurrentUsername() const
{
    return currentUsername;
}

void userlogin::on_pushButton_login_clicked()
{
    QString username = ui->lineEdit_username->text().trimmed();
    QString password = ui->lineEdit_password->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名或密码不能为空");
        return;
    }

    // 对用户输入的密码进行哈希处理
    QString hashedPassword = hashPassword(password);

    Sqlmng* sqlManager = Sqlmng::instance();//调用数据库链接
    // 调用Sqlmng的登录验证接口
    bool loginSuccess = false;
    int userRole = -1;

    if (sqlManager->login(username, hashedPassword, &loginSuccess, &userRole)) {
        if (loginSuccess) {
            currentUsername = username;
            currentUserRole = userRole;

            currentUserId = sqlManager->getUserIdByUsername(username);
            if (currentUserId != -1) {
                g_currentUserId = currentUserId; // 更新全局变量
                qDebug() << "用户ID获取成功:" << currentUserId;
            } else {
                qDebug() << "用户ID获取失败，使用默认值-1";
                // 这里应该处理错误，可能是数据库问题或用户数据不完整
            }

            switch (userRole) {
            case ROLE_USER: currentUserRoleStr = "普通用户"; break;
            case ROLE_STAFF: currentUserRoleStr = "工作人员"; break;
            case ROLE_ADMIN: currentUserRoleStr = "管理员"; break;
            default: currentUserRoleStr = "未知角色";
            }
            // 更新最后登录时间（由Sqlmng统一处理）
            sqlManager->updateLastLogin(username);

            // 根据角色显示不同欢迎信息
            QString roleText;
            switch (userRole) {
            case ROLE_USER: roleText = "普通用户"; break;
            case ROLE_STAFF: roleText = "工作人员"; break;
            case ROLE_ADMIN: roleText = "管理员"; break;
            default: roleText = "未知角色";
            }

            QMessageBox::information(this, "登录成功",
                                     QString("欢迎回来，%1！\n当前身份：%2")
                                     .arg(username)
                                     .arg(roleText));

            // 根据角色显示不同界面
            if (userRole == ROLE_ADMIN) {
                showAdminInterface();
            } else if (userRole == ROLE_STAFF) {
                showStaffInterface();
            } else {
                showUserInterface();
            }

            accept(); // 关闭登录窗口
        } else {
            QMessageBox::warning(this, "登录失败", "用户名或密码错误");
        }
    } else {
        QMessageBox::critical(this, "数据库错误", "无法验证用户信息");
    }
}

void userlogin::showAdminInterface() {
    managerwindow *a = new managerwindow;
    a->setWindowTitle("智慧小区系统——管理员");
    a->show();
    // 在状态栏显示当前登录用户和当前时间
    a->statusBar()->showMessage(QString("当前用户: %1 (%2), 当前时间: %3")
                                .arg(currentUsername)
                                .arg(currentUserRoleStr)
                                .arg(getCurrentTime()));
}

void userlogin::showStaffInterface() {
    workerWindow *b = new workerWindow;
    b->setWindowTitle("智慧小区系统——工作人员");
    b->show();
    // 在状态栏显示当前登录用户和当前时间
    b->statusBar()->showMessage(QString("当前用户: %1 (%2), 当前时间: %3")
                                .arg(currentUsername)
                                .arg(currentUserRoleStr)
                                .arg(getCurrentTime()));
}

void userlogin::showUserInterface() {
    userWindow *c = new userWindow;
    c->setWindowTitle("智慧小区系统——业主");
    c->show();
    // 在状态栏显示当前登录用户和当前时间
    c->statusBar()->showMessage(QString("当前用户: %1 (%2), 当前时间: %3")
                                .arg(currentUsername)
                                .arg(currentUserRoleStr)
                                .arg(getCurrentTime()));
}

void userlogin::on_pushButton_esc_clicked()
{
    close();
}
// 全局函数实现
int getCurrentUserId()
{
    if (g_loginInstance) {
        return g_loginInstance->getCurrentUserId();
    }
    return g_currentUserId;
}

void resetCurrentUserId()
{
    if (g_loginInstance) {
        g_loginInstance->resetCurrentUserId();
    } else {
        g_currentUserId = -1;
    }
}
