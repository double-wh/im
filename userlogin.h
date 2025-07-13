#ifndef USERLOGIN_H
#define USERLOGIN_H

#include <QDialog>
#include <QMessageBox>
#include <QDateTimeEdit>
#include <managerwindow.h>
#include <userwindow.h>
#include <workerwindow.h>
#include <QCryptographicHash>//一堆头文件不认识的自己去帮助界面查一下
#include "sqlmng.h"
#include <QString>
#include <QDateTime>

namespace Ui {
class userlogin;
}

class userlogin : public QDialog
{
    Q_OBJECT

public:
    enum UserRole {             //设置不同类型用户对应的代号便于比对
        ROLE_USER = 0,      // 普通用户
        ROLE_STAFF = 1,     // 工作人员
        ROLE_ADMIN = 2      // 管理员
    };
    explicit userlogin(QWidget *parent = nullptr);
    ~userlogin();
    void showAdminInterface();
    void showStaffInterface();
    void showUserInterface();
    static QString hashPassword(const QString &password);
    static const QString FIXED_SALT; // 声明静态常量


    // 用户ID管理
    int getCurrentUserId() const;
    void resetCurrentUserId();

    // 用户角色管理
    QString getCurrentUserRoleStr() const;
    int getCurrentUserRole() const;

    // 其他辅助函数
    static QString getCurrentTime();

    // 获取当前用户名
    QString getCurrentUsername() const;


private slots:
    void on_pushButton_login_clicked();

    void on_pushButton_esc_clicked();


private:
    Ui::userlogin *ui;
    int currentUserRole;  // 记录当前用户角色
    QString currentUsername;  // 记录当前用户名
    QString currentUserRoleStr; //记录角色身份名
    int currentUserId; //存储当前用户的userid
    bool hasPermission(int requiredRole);  // 权限检查函数
    Sqlmng* sqlManager; // 添加Sqlmng指针
};
int getCurrentUserId();


#endif // USERLOGIN_H
