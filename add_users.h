#ifndef ADD_USERS_H
#define ADD_USERS_H

#include <QDialog>
#include <QMap>

namespace Ui {
class add_users;
}

class add_users : public QDialog
{
    Q_OBJECT

public:
    explicit add_users(QWidget *parent = nullptr);
    ~add_users();
    void AddUser();

    // 获取用户输入数据
    QString getUsername() const;
    QString getPassword() const;
    QString getRole() const;
    QString getTel() const;
    QString getPosition() const;
    static QMap<QString, int> getRoleMap() {
        QMap<QString, int> map;
        map["业主用户"] = 0;
        map["员工"] = 1;
        map["管理员"] = 2;
        return map;
    }

signals:
    // 数据确认信号
    void userDataReady(const QString& username, const QString& password,
                       int roleValue, const QString& tel, const QString& position);


private slots:
    void on_pushButton_yes_clicked();

private:
    Ui::add_users *ui;
    QStringList roles;  // 假设roles已在构造函数中初始化
    QMap<QString, int> roleMap;
};

#endif // ADD_USERS_H
