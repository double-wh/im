#include "userlogin.h"
#include "ui_userlogin.h"

userlogin::userlogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::userlogin)
{
    ui->setupUi(this);
    connect(ui->pushButton_esc, &QPushButton::clicked, this, &userlogin::close);
    sqlManager = Sqlmng::getInstance(); // 获取Sqlmng单例
}

userlogin::~userlogin()
{
    delete ui;
}
QString userlogin::hashPassword(const QString& password, const QString& salt)
{
    QByteArray data = (password + salt).toUtf8();
    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(data);
    return hash.result().toHex();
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
    QString hashedPassword = hashPassword(password, username); // 使用用户名作为盐值

    // 调用Sqlmng的登录验证接口
    bool loginSuccess = false;
    int userRole = -1;

    if (sqlManager->login(username, hashedPassword, &loginSuccess, &userRole)) {
        if (loginSuccess) {
            currentUsername = username;
            currentUserRole = userRole;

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
}

void userlogin::showStaffInterface() {
    workerWindow *b = new workerWindow;
    b->setWindowTitle("智慧小区系统——工作人员");
    b->show();
}

void userlogin::showUserInterface() {
    userWindow *c = new userWindow;
    c->setWindowTitle("智慧小区系统——业主");
    c->show();
}

void userlogin::on_pushButton_esc_clicked()
{
    close();
}
