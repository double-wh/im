#include "user_info.h"
#include "ui_user_info.h"

#include <add_people.h>
#include "sqlmng.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>
#include <QComboBox>
#include <QHeaderView>
#include <QInputDialog>
#include <userlogin.h>

User_Info::User_Info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::User_Info),
    m_sqlmng(Sqlmng::instance()),
    m_editing(false),
    m_editRow(-1)
{
    ui->setupUi(this);

    // 初始化模型和视图
    initModel();
    ui->tableView->setModel(&m_model);

    // ===== 设置表格为只读模式 =====
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers); // 禁用所有编辑触发
    ui->tableView->setSortingEnabled(false); // 禁用排序
    ui->tableView->horizontalHeader()->setSectionsClickable(false); // 禁止表头点击
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // 设置选择行为
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    // 初始化搜索条件下拉框
    ui->cb_search->addItem("用户ID");
    ui->cb_search->addItem("用户名");
    ui->cb_search->addItem("电话号码");
    ui->cb_search->setCurrentIndex(0); // 默认选择用户ID

    // 设置输入框占位符
    ui->le_search->setPlaceholderText("输入搜索内容");

    // 连接按钮
  //  connect(ui->bt_adduser, &QPushButton::clicked, this, &User_Info::on_bt_adduser_clicked);

    connect(ui->bt_search, &QPushButton::clicked, this, &User_Info::on_bt_search_clicked);
    connect(ui->bt_reset, &QPushButton::clicked, this, &User_Info::on_bt_reset_clicked);
    connect(ui->bt_revise, &QPushButton::clicked, this, &User_Info::on_bt_edit_clicked); // 修改按钮连接

    // 加载数据
    loadDataFromDB();
}

User_Info::~User_Info()
{
    delete ui;
}

void User_Info::initModel()
{
    m_model.clear();
    m_model.setHorizontalHeaderLabels(
                QStringList{"用户ID","用户名","密码","权限","联系方式","备注","职位","最近一次登录","创建时间","修改时间","查询时间"}
                );
}

void User_Info::loadDataFromDB(const QString& filter)
{
    // 获取数据库连接
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        qWarning() << "数据库未打开";
        QMessageBox::critical(this, "数据库错误", "无法连接数据库");
        return;
    }

    // 执行查询
    QSqlQuery query(db);
    QString sql = "SELECT userid,username,password,role,tel,note,position,last_login,create_time,update_time,search_time FROM users";

    // 添加过滤条件
    if (!filter.isEmpty()) {
        sql += " WHERE " + filter;
    }

    if (!query.exec(sql)) {
        qWarning() << "查询失败:" << query.lastError().text();
        qWarning() << "SQL:" << sql;
        QMessageBox::critical(this, "查询错误", "无法获取用户信息: " + query.lastError().text());
        return;
    }

    // 清空旧数据并重新初始化表头
    m_model.removeRows(0, m_model.rowCount());

    // 填充数据
    int rowCount = 0;
    while (query.next()) {
        QList<QStandardItem*> rowItems;

        // 遍历所有11个字段
        for (int col = 0; col < 11; ++col) {
            QVariant value = query.value(col);
            QString displayText = value.isNull() ? "" : value.toString();

            // 特殊处理日期时间字段
            if (col == 7 || col == 8 || col == 9 || col == 10) { // 日期时间字段
                if (!displayText.isEmpty()) {
                    QDateTime dt = QDateTime::fromString(displayText, "yyyy-MM-dd HH:mm:ss");
                    displayText = dt.toString("yyyy/MM/dd HH:mm");
                }
            }

            QStandardItem *item = new QStandardItem(displayText);
            item->setTextAlignment(Qt::AlignCenter);
            item->setEditable(false); // 默认不可编辑
            rowItems.append(item);
        }

        m_model.appendRow(rowItems);
        rowCount++;
    }
    qDebug() << "加载了" << rowCount << "行用户数据";


    if (rowCount > 0) {
        QList<QStandardItem*> footerItems;
        // 创建统计行，标记为footer
        QStandardItem *footerItem = new QStandardItem(QString("总计: %1 个用户").arg(rowCount));
        footerItem->setData("footer", Qt::UserRole); // 设置用户数据标记
        footerItem->setTextAlignment(Qt::AlignRight);
        footerItem->setEditable(false); // 设置统计行为不可编辑
        footerItems.append(footerItem);

        // 为其他列创建空项
        for (int i = 1; i < 11; i++) {
            QStandardItem *emptyItem = new QStandardItem("");
            emptyItem->setEditable(false); // 设置空项为不可编辑
            footerItems.append(emptyItem);
        }

        m_model.appendRow(footerItems);
        ui->tableView->setSpan(m_model.rowCount() - 1, 0, 1, 11); // 合并所有列
    }

}

// 刷新数据
void User_Info::on_bt_adduser_clicked()
{
    add_people dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString username = dialog.getUsername();
        QString password = dialog.getPassword();
        QString tel = dialog.getTel();
        QString note = dialog.getNote();

        if (username.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(this, "输入错误", "用户名和密码不能为空");
            return;
        }

        // 调用添加用户函数
        if (addUserToDatabase(username, password, tel, note)) {
            QMessageBox::information(this, "成功", "用户添加成功");
            refreshData(); // 刷新表格显示
        } else {
            QMessageBox::critical(this, "错误", "添加用户失败");
        }
    }
}

bool User_Info::addUserToDatabase(const QString &username, const QString &password,
                                  const QString &tel, const QString &note)
{
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        qCritical() << "数据库未打开！";
        return false;
    }
    QString HashedPassword = userlogin::hashPassword(password);

    QSqlQuery query(db);
    // 只插入提供的字段，其他字段由数据库默认值处理
    query.prepare("INSERT INTO users (username, password, role, tel, note, create_time) "
                  "VALUES (:username, :password, :role, :tel, :note, :create_time)");

    // 绑定值
    query.bindValue(":username", username);
    query.bindValue(":password", HashedPassword);
    query.bindValue(":role", 0); // 权限默认为0
    query.bindValue(":tel", tel);
    query.bindValue(":note", note);
    query.bindValue(":create_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    if (!query.exec()) {
        qCritical() << "插入用户失败:" << query.lastError().text();
        qCritical() << "错误详情:" << query.lastError().databaseText();
        qCritical() << "SQL:" << query.lastQuery();
        return false;
    }

    qDebug() << "成功添加用户:" << username;
    qDebug() << "最后插入ID:" << query.lastInsertId().toString();

    return true;
}

void User_Info::refreshData()
{
    loadDataFromDB(buildSearchFilter());
    ui->tableView->viewport()->update();
    m_editing = false; // 退出编辑模式
    ui->bt_revise->setText("修改"); // 恢复按钮文本
}

void User_Info::showEvent(QShowEvent *event)
{
    refreshData();
    QWidget::showEvent(event);
}

//删除数据
void User_Info::on_bt_canceluser_clicked()
{
    // 获取表格的选择模型
    QItemSelectionModel *selectionModel = ui->tableView->selectionModel();

    // 获取选中的行
    QModelIndexList selectedRows = selectionModel->selectedRows();

    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择要删除的用户");
        return;
    }

    // 确认对话框
    int rowCount = selectedRows.count();
    QString message = QString("确定要删除选中的 %1 个用户吗？").arg(rowCount);

    if (QMessageBox::question(this, "确认删除", message,
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) {
        return;
    }

    // 遍历所有选中的行
    int deletedCount = 0;
    for (const QModelIndex &index : selectedRows) {
        int row = index.row();

        // 检查是否是统计行（最后一行）
        QStandardItem *item = m_model.item(row, 0);
        if (item && item->data(Qt::UserRole).toString() == "footer") {
            QMessageBox::warning(this, "删除失败", "不能删除统计行!");
            continue;
        }

        // 获取用户ID（第一列）
        QStandardItem *idItem = m_model.item(row, 0);
        if (!idItem) continue;

        QString userid = idItem->text();

        // 删除数据库中的用户
        if (deleteUserFromDatabase(userid)) {
            deletedCount++;
        } else {
            QMessageBox::warning(this, "删除失败",
                                 QString("无法删除用户 %1").arg(userid));
        }
    }

    // 刷新表格
    refreshData();
    ui->tableView->clearSelection();
      ui->tableView->selectionModel()->clearCurrentIndex();
    QMessageBox::information(this, "操作完成",
                             QString("成功删除了 %1 个用户").arg(deletedCount));
}

// 实现删除用户的数据库操作
bool User_Info::deleteUserFromDatabase(const QString &userid)
{
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        qCritical() << "数据库未打开！";
        return false;
    }

    // 使用事务
    db.transaction();

    QSqlQuery query(db);
    query.prepare("DELETE FROM users WHERE userid = :userid");
    query.bindValue(":userid", userid);

    if (!query.exec()) {
        db.rollback();
        qCritical() << "删除用户失败:" << query.lastError().text();
        qCritical() << "错误详情:" << query.lastError().databaseText();
        qCritical() << "SQL:" << query.lastQuery();

        // 外键约束错误处理
        if (query.lastError().text().contains("foreign key constraint", Qt::CaseInsensitive)) {
            QMessageBox::critical(this, "错误",
                "该用户已被其他数据引用，无法删除!\n请先解除相关绑定");
        }

        return false;
    }

    // 检查是否成功删除
    if (query.numRowsAffected() <= 0) {
        db.rollback();
        qWarning() << "未找到用户ID:" << userid;
        return false;
    }

    db.commit();
    qDebug() << "成功删除用户:" << userid;
    return true;
}

// 搜索按钮功能
void User_Info::on_bt_search_clicked()
{
    QString filter = buildSearchFilter();
    loadDataFromDB(filter);
}

// 重置按钮功能
void User_Info::on_bt_reset_clicked()
{
    ui->le_search->clear();
    ui->cb_search->setCurrentIndex(0);
    loadDataFromDB();
}

// 构建搜索条件
QString User_Info::buildSearchFilter() const
{
    QString searchText = ui->le_search->text().trimmed();

    if (searchText.isEmpty()) {
        return ""; // 空搜索条件表示获取所有数据
    }

    // 获取当前选择的搜索类型
    QString searchType = ui->cb_search->currentText();

    if (searchType == "用户ID") {
        // 用户ID搜索 - 精确匹配
        bool isNumeric;
        int userId = searchText.toInt(&isNumeric);

        if (isNumeric) {
            return QString("userid = %1").arg(userId);
        } else {
            QMessageBox::warning(const_cast<User_Info*>(this), "输入错误", "用户ID必须是数字");
            return "0=1"; // 返回一个不可能的条件（无结果）
        }
    }
    else if (searchType == "用户名") {
        // 用户名搜索 - 模糊匹配
        return QString("username LIKE '%%1%'").arg(searchText);
    }
    else if (searchType == "电话号码") {
        // 电话号码搜索 - 模糊匹配
        return QString("tel LIKE '%%1%'").arg(searchText);
    }

    // 默认返回空条件（显示所有数据）
    return "";
}

// 设置行可编辑状态
void User_Info::setRowEditable(int row, bool editable)
{
    // 设置该行所有单元格的可编辑状态
    for (int col = 0; col < m_model.columnCount(); ++col) {
        QStandardItem *item = m_model.item(row, col);
        if (item) {
            // 某些字段不可编辑（如用户ID、创建时间等）
            bool isEditable = editable;

            // 用户ID、权限、最近登录、创建时间、修改时间、查询时间不可编辑
            if (col == 0 || col == 3 || col == 7 || col == 8 || col == 9 || col == 10) {
                isEditable = false;
            }

            item->setEditable(isEditable);
        }
    }
}

// 修改/保存按钮功能
void User_Info::on_bt_edit_clicked()
{
    // 获取当前选中的行
    QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
    QModelIndexList selectedRows = selectionModel->selectedRows();

    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择要修改的用户");
        return;
    }

    int row = selectedRows.first().row();

    // 检查是否是统计行（最后一行）
    QStandardItem *item = m_model.item(row, 0);
    if (item && item->data(Qt::UserRole).toString() == "footer") {
        QMessageBox::warning(this, "操作失败", "不能修改统计行!");
        return;
    }

    // 获取用户ID（第一列）
    QStandardItem *idItem = m_model.item(row, 0);
    if (!idItem) {
        QMessageBox::critical(this, "错误", "无法获取用户ID");
        return;
    }
    QString userid = idItem->text();

    if (!m_editing) {
        // 进入编辑模式
        m_editing = true;
        m_editRow = row;
        ui->bt_revise->setText("保存修改");

        // 设置该行可编辑
        setRowEditable(row, true);

        // 启用编辑触发
        ui->tableView->setEditTriggers(QAbstractItemView::DoubleClicked |
                                      QAbstractItemView::EditKeyPressed);

        // 选中该行并设置焦点
        ui->tableView->selectRow(row);
        ui->tableView->setFocus();

        QMessageBox::information(this, "编辑模式", "现在可以修改用户信息。修改完成后点击'保存修改'按钮。");
    } else {
        // 保存修改
        if (row != m_editRow) {
            QMessageBox::warning(this, "警告", "请先完成当前编辑的用户");
            return;
        }

        // 收集修改后的数据
        QString username = m_model.item(row, 1)->text();
        QString password = m_model.item(row, 2)->text();
        QString tel = m_model.item(row, 4)->text();
        QString note = m_model.item(row, 5)->text();
        QString position = m_model.item(row, 6)->text();

        // 验证必填字段
        if (username.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(this, "输入错误", "用户名和密码不能为空");
            return;
        }

        // 更新数据库
        if (updateUserInDatabase(userid, username, password, tel, note, position)) {
            QMessageBox::information(this, "成功", "用户信息更新成功");

            // 退出编辑模式
            m_editing = false;
            m_editRow = -1;
            ui->bt_revise->setText("修改");

            // 设置该行不可编辑
            setRowEditable(row, false);

            // 恢复只读模式
            ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

            // 刷新数据（或只需更新修改时间）
            refreshData();
        } else {
            QMessageBox::critical(this, "错误", "更新用户信息失败");
        }
    }
}

// 更新用户信息到数据库
bool User_Info::updateUserInDatabase(const QString &userid, const QString &username,
                                     const QString &password, const QString &tel,
                                     const QString &note, const QString &position)
{
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        qCritical() << "数据库未打开！";
        return false;
    }

    // 使用事务
    db.transaction();

    QSqlQuery query(db);
    query.prepare("UPDATE users SET "
                  "username = :username, "
                  "password = :password, "
                  "tel = :tel, "
                  "note = :note, "
                  "position = :position, "
                  "update_time = :update_time "
                  "WHERE userid = :userid");

    // 绑定值
    query.bindValue(":username", username);
    query.bindValue(":password", password);
    query.bindValue(":tel", tel);
    query.bindValue(":note", note);
    query.bindValue(":position", position);
    query.bindValue(":update_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":userid", userid);

    if (!query.exec()) {
        db.rollback();
        qCritical() << "更新用户失败:" << query.lastError().text();
        qCritical() << "错误详情:" << query.lastError().databaseText();
        qCritical() << "SQL:" << query.lastQuery();
        return false;
    }

    if (query.numRowsAffected() <= 0) {
        db.rollback();
        qWarning() << "未找到用户ID:" << userid;
        return false;
    }

    db.commit();
    qDebug() << "成功更新用户:" << userid;
    return true;
}
























