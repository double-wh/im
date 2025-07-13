#ifndef WUYEMANAGERWINDOW_H
#define WUYEMANAGERWINDOW_H

#include <QDialog>
#include <QStandardItemModel>
#include <QSqlRecord>

namespace Ui {
class wuyemanagerwindow;
}

class wuyemanagerwindow : public QDialog
{
    Q_OBJECT

public:
    explicit wuyemanagerwindow(QWidget *parent = nullptr);
    ~wuyemanagerwindow();

private slots:
    void onAddUser(const QString &username, const QString &password, int roleValue, const QString &tel, const QString &position);      // 添加用户
    void onDeleteUser();   // 删除用户
    void onEditUser();     // 编辑用户
    void onSearch();      // 执行搜索
    void onResetSearch(); // 重置搜索



    void on_btn_add_clicked();

private:
    Ui::wuyemanagerwindow *ui;
    QStandardItemModel *userModel;

    void initUI();
    void loadUserData();
    void setupConnections();

    // 直接在模型中更新行
    void updateUserRow(int row, const QSqlRecord &record);
    void addUserRow(const QSqlRecord &record);
    QString currentFilter;
};

#endif // WUYEMANAGERWINDOW_H
