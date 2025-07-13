#include "wuyemanagerwindow.h"
#include "ui_wuyemanagerwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QInputDialog>
#include "sqlmng.h"
#include "userlogin.h"
#include "add_users.h"

wuyemanagerwindow::wuyemanagerwindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::wuyemanagerwindow),
    userModel(new QStandardItemModel(this)),
    currentFilter("")
{
    ui->setupUi(this);
    this->setWindowTitle("物业管理系统 - 用户信息");

    // 初始化UI并加载数据
    initUI();
    setupConnections();
    loadUserData();
}

wuyemanagerwindow::~wuyemanagerwindow()
{
    delete ui;
}

void wuyemanagerwindow::initUI()
{
    // 设置表头
    userModel->setHorizontalHeaderLabels({
                                             "用户ID",
                                             "用户名",
                                             "密码",
                                             "角色",
                                             "电话",
                                             "职位",
                                             "最后登录时间"
                                         });

    // 设置表格属性
    ui->tableView->setModel(userModel);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->resizeColumnsToContents();//

    // 设置按钮文本
    ui->btn_add->setText("添加用户");
    ui->btn_delete->setText("删除用户");
    ui->btn_edit->setText("编辑用户");

    // 设置搜索框提示文本
    ui->searchLineEdit->setPlaceholderText("搜索用户ID、用户姓名、角色、电话或职位");
}

void wuyemanagerwindow::setupConnections()
{
    // 连接按钮信号和槽

    connect(ui->btn_delete, &QPushButton::clicked, this, &wuyemanagerwindow::onDeleteUser);
    connect(ui->btn_edit, &QPushButton::clicked, this, &wuyemanagerwindow::onEditUser);
    connect(ui->searchButton, &QPushButton::clicked, this, &wuyemanagerwindow::onSearch);
    connect(ui->resetButton, &QPushButton::clicked, this, &wuyemanagerwindow::onResetSearch);
}

void wuyemanagerwindow::loadUserData()
{
    // 通过单例获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();

    // 检查数据库连接状态
    if (!sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误",
                              "数据库连接失败:\n" + sqlManager->database().lastError().text());
        return;
    }

    // 清除旧数据
    userModel->removeRows(0, userModel->rowCount());

    // 构建SQL查询语句
    QString sql = "SELECT userid, username,password,role, tel, position, last_login FROM users";

    if (!currentFilter.isEmpty()) {
        sql += " WHERE userid LIKE :filter"
               " OR password LIKE :filter"
               " OR username LIKE :filter "
               " OR tel LIKE :filter "
               " OR position LIKE :filter"
               " OR last_login LIKE :filter";

    }

    // 准备查询
    QSqlQuery query(sqlManager->database());
    query.prepare(sql);

    // 绑定参数（如果有搜索条件）
    if (!currentFilter.isEmpty()) {
        QString filterPattern = "%" + currentFilter + "%";
        query.bindValue(":filter", filterPattern);
    }

    // 执行查询
    if (!query.exec()) {
        QMessageBox::warning(this, "查询错误",
                             "获取用户数据失败:\n" + query.lastError().text());
        return;
    }

    // 获取数据
    while (query.next()) {
        addUserRow(query.record());
    }

    // 自动调整列宽
    ui->tableView->resizeColumnsToContents();
}

// 添加新行到模型
void wuyemanagerwindow::addUserRow(const QSqlRecord &record)
{
    int row = userModel->rowCount();
    userModel->insertRow(row);
    updateUserRow(row, record);
}

// 更新模型中的行
// 执行搜索
void wuyemanagerwindow::onSearch()
{
    // 确保使用ui->searchLineEdit
    if (!ui->searchLineEdit) return;

    currentFilter = ui->searchLineEdit->text().trimmed();
    loadUserData();
}

void wuyemanagerwindow::onResetSearch()
{
    // 确保使用ui->searchLineEdit
    if (!ui->searchLineEdit) return;

    ui->searchLineEdit->clear();
    currentFilter = "";
    loadUserData();
}
void wuyemanagerwindow::updateUserRow(int row, const QSqlRecord &record)
{
    // 用户ID
    userModel->setItem(row, 0, new QStandardItem(record.value("userid").toString()));

    // 用户名
    userModel->setItem(row, 1, new QStandardItem(record.value("username").toString()));
    userModel->setItem(row, 2, new QStandardItem(record.value("password").toString()));

    // 角色
    int role = record.value("role").toInt();
    QString roleText;
    switch (role) {
    case 0: roleText = "普通用户"; break;
    case 1: roleText = "物业人员"; break;
    case 2: roleText = "管理员"; break;
    default: roleText = "未知";
    }
    userModel->setItem(row, 3, new QStandardItem(roleText));

    // 电话
    QString tel = record.value("tel").toString();
    userModel->setItem(row, 4, new QStandardItem(tel.isEmpty() ? "N/A" : tel));

    // 职位
    QString position = record.value("position").toString();
    userModel->setItem(row, 5, new QStandardItem(position.isEmpty() ? "N/A" : position));

    // 最后登录时间
    QDateTime lastLogin = record.value("last login").toDateTime();
    QString loginText = lastLogin.isValid() ?
                lastLogin.toString("yyyy-MM-dd HH:mm:ss") :
                "从未登录";
    userModel->setItem(row, 6, new QStandardItem(loginText));
}



void wuyemanagerwindow::onAddUser(const QString& username, const QString& password,
                                  int roleValue, const QString& tel, const QString& position)
{
    // 通过单例获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();
    if (!sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接失败");
        return;
    }

    // 执行插入操作
    QSqlQuery query(sqlManager->database());
    query.prepare("INSERT INTO users (username, password, role, tel, position) "
                  "VALUES (:username, :password, :role, :tel, :position)");
    query.bindValue(":username", username);
    query.bindValue(":password", userlogin::hashPassword(password));  // 假设这是密码哈希函数

    // 直接使用传入的 roleValue，无需映射
    query.bindValue(":role", roleValue);

    query.bindValue(":tel", tel);
    query.bindValue(":position", position);

    if (!query.exec()) {
        QMessageBox::critical(this, "添加失败", "添加用户失败:\n" + query.lastError().text());
        return;
    }

    // 获取新添加的用户记录
    if (query.exec("SELECT * FROM users WHERE userid = last_insert_rowid()")) {
        if (query.next()) {
            // 直接添加到模型
            addUserRow(query.record());
            ui->tableView->resizeColumnsToContents();

            // 滚动到最后一行
            QModelIndex lastIndex = userModel->index(userModel->rowCount()-1, 0);
            ui->tableView->scrollTo(lastIndex);

            QMessageBox::information(this, "成功", "用户添加成功!");
            return;
        }
    }

    // 如果无法获取新记录，重新加载所有数据
    loadUserData();
    QMessageBox::information(this, "成功", "用户添加成功!");
}

void wuyemanagerwindow::onDeleteUser()
{
    // 获取选中的行
    QModelIndexList selectedIndexes = ui->tableView->selectionModel()->selectedRows();
    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择一个用户");
        return;
    }

    int row = selectedIndexes.first().row();
    QString userId = userModel->item(row, 0)->text();
    QString username = userModel->item(row, 1)->text();

    // 确认删除
    if (QMessageBox::question(this, "确认删除",
                              QString("确定要删除用户 [%1] (%2) 吗?").arg(username).arg(userId),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    // 通过单例获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();
    if (!sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接失败");
        return;
    }

    // 执行删除操作
    QSqlQuery query(sqlManager->database());
    query.prepare("DELETE FROM users WHERE userid = :id");
    query.bindValue(":id", userId);

    if (!query.exec()) {
        QMessageBox::critical(this, "删除失败", "删除用户失败:\n" + query.lastError().text());
        return;
    }

    if (query.numRowsAffected() > 0) {
        // 直接从模型中删除行
        userModel->removeRow(row);
        QMessageBox::information(this, "成功", "用户删除成功!");
    } else {
        QMessageBox::warning(this, "失败", "未找到要删除的用户");
    }
}

void wuyemanagerwindow::onEditUser()
{
    // 获取选中的行
    QModelIndexList selectedIndexes = ui->tableView->selectionModel()->selectedRows();
    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择一个用户");
        return;
    }

    int row = selectedIndexes.first().row();
    QString userId = userModel->item(row, 0)->text();
    QString currentUsername = userModel->item(row, 1)->text();
    QString currentpassword = userModel->item(row, 2)->text();
    QString currentRole = userModel->item(row, 3)->text();
    QString currentTel = userModel->item(row, 4)->text();
    QString currentPosition = userModel->item(row, 5)->text();

    // 弹出对话框编辑用户信息
    bool ok;
    QString newUsername = QInputDialog::getText(this, "编辑用户", "用户名:",
                                                QLineEdit::Normal, currentUsername, &ok);
    if (!ok) return;
    QString newpassword = QInputDialog::getText(this, "编辑用户", "密码:",
                                                QLineEdit::Normal, currentpassword, &ok);
    if (!ok) return;

    QString newTel = QInputDialog::getText(this, "编辑用户", "电话:",
                                           QLineEdit::Normal, currentTel, &ok);
    if (!ok) return;


    QString newPosition = QInputDialog::getText(this, "编辑用户", "职位:",
                                                QLineEdit::Normal, currentPosition, &ok);
    if (!ok) return;

    QStringList roles = {"普通用户", "物业人员", "管理员"};
    int currentRoleIndex = roles.indexOf(currentRole);
    if (currentRoleIndex == -1) currentRoleIndex = 0;

    QString newRole = QInputDialog::getItem(this, "编辑用户", "角色:",
                                            roles, currentRoleIndex, false, &ok);
    if (!ok) return;

    int newRoleValue = roles.indexOf(newRole);

    // 通过单例获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();
    if (!sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接失败");
        return;
    }

    // 执行更新操作
    QSqlQuery query(sqlManager->database());
    query.prepare("UPDATE users SET "
                  "username = :username, "
                  "password=:password,"
                  "role = :role, "
                  "tel = :tel, "
                  "position = :position "
                  "WHERE userid = :id");
    query.bindValue(":username", newUsername);
    query.bindValue(":password", newpassword);
    query.bindValue(":role", newRoleValue);
    query.bindValue(":tel", newTel);
    query.bindValue(":position", newPosition);
    query.bindValue(":id", userId);

    if (!query.exec()) {
        QMessageBox::critical(this, "更新失败", "更新用户信息失败:\n" + query.lastError().text());
        return;
    }

    if (query.numRowsAffected() > 0) {
        // 更新模型中的行数据
        userModel->item(row, 1)->setText(newUsername);
        userModel->item(row, 2)->setText(newpassword);
        userModel->item(row, 3)->setText(newRole);
        userModel->item(row, 4)->setText(newTel.isEmpty() ? "N/A" : newTel);
        userModel->item(row, 5)->setText(newPosition.isEmpty() ? "N/A" : newPosition);

        QMessageBox::information(this, "成功", "用户信息更新成功!");
    } else {
        QMessageBox::warning(this, "失败", "未找到要更新的用户");
    }
}

void wuyemanagerwindow::on_btn_add_clicked()
{

    add_users dialog(this);
    // 连接对话框的信号到槽函数
    connect(&dialog, &add_users::userDataReady, this, &wuyemanagerwindow::onAddUser);
    dialog.exec();  // 显示对话框
}
