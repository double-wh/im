#include "repair_info.h"
#include "ui_repair_info.h"
#include "sqlmng.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QComboBox>

Repair_info::Repair_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Repair_info),
    m_sqlmng(Sqlmng::instance())
{
    ui->setupUi(this);
    setWindowTitle("维修信息管理");

    // 初始化模型和视图
    initModel();
    ui->tableView->setModel(&m_model);

    // ===== 设置表格为只读模式 =====
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSortingEnabled(false);
    ui->tableView->horizontalHeader()->setSectionsClickable(false);
    // ===== 只读设置结束 =====

    // 设置表头自适应
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 设置选择行为
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);

    // 初始化搜索条件下拉框 - 添加"用户名"选项
    ui->cb_search->addItem("维修ID");
    ui->cb_search->addItem("用户名");  // 新增用户名搜索
    ui->cb_search->addItem("故障类型");
    ui->cb_search->addItem("维修状态");
    ui->cb_search->setCurrentIndex(0);

    // 设置输入框占位符
    ui->le_search->setPlaceholderText("输入搜索内容");

    // 连接按钮
    connect(ui->bt_repair, &QPushButton::clicked, this, &Repair_info::on_bt_repair_clicked);
    connect(ui->bt_search, &QPushButton::clicked, this, &Repair_info::on_bt_search_clicked);
    connect(ui->bt_reset, &QPushButton::clicked, this, &Repair_info::on_bt_reset_clicked);

    // 加载数据
    loadDataFromDB();
}

Repair_info::~Repair_info()
{
    delete ui;
}

void Repair_info::initModel()
{
    m_model.clear();
    // 设置表头 - 将"用户ID"改为"用户名"
    m_model.setHorizontalHeaderLabels(
                QStringList{"维修ID", "用户名", "故障信息", "故障类型",
                            "维修状态", "质量评价", "服务评价", "效率评价", "维修建议"}
                );
}

QString Repair_info::getUsernameByUserid(int userid) const
{
    if (userid == 0) {
        return ""; // 0表示没有用户
    }

    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        qCritical() << "数据库未打开!";
        return QString::number(userid); // 返回ID作为后备
    }

    QSqlQuery query(db);
    query.prepare("SELECT username FROM users WHERE userid = :userid");
    query.bindValue(":userid", userid);

    if (!query.exec()) {
        qCritical() << "查询用户名失败:" << query.lastError().text();
        return QString::number(userid);
    }

    if (query.next()) {
        return query.value(0).toString();
    }

    // 没有找到用户，返回ID字符串
    return QString::number(userid);
}

void Repair_info::loadDataFromDB(const QString& filter)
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
    QString sql = "SELECT repairid, userid, fault_info, fault_type, repair_statu, "
                  "quality, service, efficiency, advice FROM repair";

    // 添加过滤条件
    if (!filter.isEmpty()) {
        sql += " WHERE " + filter;
    }

    if (!query.exec(sql)) {
        qWarning() << "查询失败:" << query.lastError().text();
        qWarning() << "SQL:" << sql;
        QMessageBox::critical(this, "查询错误", "无法获取维修信息: " + query.lastError().text());
        return;
    }

    // 清空旧数据并重新初始化表头
    m_model.removeRows(0, m_model.rowCount());

    // 填充数据
    int rowCount = 0;
    while (query.next()) {
        QList<QStandardItem*> rowItems;

        // 遍历所有9个字段
        for (int col = 0; col < 9; ++col) {
            QVariant value = query.value(col);
            QString displayText;

            // 特殊处理第二列（用户ID）和第四列（维修状态）
            if (col == 1) { // 用户ID列 -> 显示用户名
                if (value.isNull()) {
                    displayText = "";
                } else {
                    int userId = value.toInt();
                    displayText = getUsernameByUserid(userId);
                }
            }
            else if (col == 4) { // 维修状态字段 (repair_statu)
                int status = value.toInt();
                if (status == 0) {
                    displayText = "未维修";
                } else if (status == 1) {
                    displayText = "已维修";
                } else {
                    displayText = "未知状态";
                }
            }
            // 其他字段
            else {
                displayText = value.isNull() ? "" : value.toString();
            }

            QStandardItem *item = new QStandardItem(displayText);
            item->setTextAlignment(Qt::AlignCenter);
            item->setEditable(false);

            // 存储原始数据（特别是维修状态）
            if (col == 4) {
                item->setData(value, Qt::UserRole); // 存储原始状态值
            }

            rowItems.append(item);
        }

        m_model.appendRow(rowItems);
        rowCount++;
    }
    qDebug() << "加载了" << rowCount << "条维修记录";

    // ============ 添加统计行 ============
    if (rowCount > 0) {
        QList<QStandardItem*> footerItems;
        // 创建统计行
        QStandardItem *footerItem = new QStandardItem(QString("总计: %1 条维修记录").arg(rowCount));
        footerItem->setTextAlignment(Qt::AlignRight);
        footerItem->setEditable(false);
        footerItems.append(footerItem);

        // 为其他列创建空项
        for (int i = 1; i < 9; i++) {
            QStandardItem *emptyItem = new QStandardItem("");
            emptyItem->setEditable(false);
            footerItems.append(emptyItem);
        }

        m_model.appendRow(footerItems);
        ui->tableView->setSpan(m_model.rowCount() - 1, 0, 1, 9); // 合并所有列
    }
    // ==================================
}

void Repair_info::refreshData()
{
    loadDataFromDB(buildSearchFilter());
}

void Repair_info::showEvent(QShowEvent *event)
{
    refreshData();
    QWidget::showEvent(event);
}

// 更新维修状态功能
void Repair_info::on_bt_repair_clicked()
{
    // 获取当前选中的行
    QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
    QModelIndexList selectedRows = selectionModel->selectedRows();

    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择一条维修记录");
        return;
    }

    int row = selectedRows.first().row();

    // 检查是否是统计行
    if (row == m_model.rowCount() - 1) {
        QMessageBox::warning(this, "错误", "不能选择统计行");
        return;
    }

    // 获取维修ID
    QStandardItem *repairIdItem = m_model.item(row, 0);
    if (!repairIdItem) {
        QMessageBox::critical(this, "错误", "无法获取维修ID");
        return;
    }
    QString repairId = repairIdItem->text();

    // 获取当前状态
    QStandardItem *statusItem = m_model.item(row, 4);
    if (!statusItem) {
        QMessageBox::critical(this, "错误", "无法获取维修状态");
        return;
    }

    // 获取原始状态值（存储在UserRole中）
    int currentStatus = statusItem->data(Qt::UserRole).toInt();

    // 检查当前状态
    if (currentStatus == 1) {
        QMessageBox::information(this, "提示", "该记录已经是已维修状态");
        return;
    }

    // 确认对话框
    if (QMessageBox::question(this, "确认更新",
                                  "确定要将维修记录 " + repairId + " 的状态更新为已维修吗?",
                                  QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    // 更新数据库
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }

    QSqlQuery query(db);
    query.prepare("UPDATE repair SET repair_statu = 1 WHERE repairid = :repairid");
    query.bindValue(":repairid", repairId);

    if (!query.exec()) {
        qCritical() << "更新状态失败:" << query.lastError().text();
        QMessageBox::critical(this, "错误", "更新状态失败: " + query.lastError().text());
    } else {
        if (query.numRowsAffected() > 0) {
            QMessageBox::information(this, "成功", "维修状态已更新为已维修");

            // 更新UI显示
            statusItem->setText("已维修");
            statusItem->setData(1, Qt::UserRole); // 更新原始状态值
        } else {
            QMessageBox::warning(this, "警告", "未找到指定的维修记录");
        }
    }
}

// 搜索按钮功能
void Repair_info::on_bt_search_clicked()
{
    QString filter = buildSearchFilter();
    loadDataFromDB(filter);
}

// 重置按钮功能
void Repair_info::on_bt_reset_clicked()
{
    ui->le_search->clear();
    ui->cb_search->setCurrentIndex(0);
    loadDataFromDB();
}

// 构建搜索条件
QString Repair_info::buildSearchFilter() const
{
    QString searchText = ui->le_search->text().trimmed();

    if (searchText.isEmpty()) {
        return ""; // 空搜索条件表示获取所有数据
    }

    // 获取当前选择的搜索类型
    QString searchType = ui->cb_search->currentText();

    if (searchType == "维修ID") {
        // 维修ID搜索 - 精确匹配
        bool isNumeric;
        int repairId = searchText.toInt(&isNumeric);
        return isNumeric ? QString("repairid = %1").arg(repairId) : "0=1";
    }
    else if (searchType == "用户名") { // 新增用户名搜索
        // 用户名搜索 - 需要先查询用户ID
        QSqlDatabase db = m_sqlmng->database();
        if (!db.isOpen()) {
            qCritical() << "数据库未打开!";
            return "0=1";
        }

        QSqlQuery query(db);
        query.prepare("SELECT userid FROM users WHERE username LIKE :username");
        query.bindValue(":username", "%" + searchText + "%");

        if (!query.exec()) {
            qCritical() << "用户名查询失败:" << query.lastError().text();
            return "0=1";
        }

        QStringList userIds;
        while (query.next()) {
            userIds.append(query.value(0).toString());
        }

        if (userIds.isEmpty()) {
            return "0=1"; // 没有匹配结果
        }

        return QString("userid IN (%1)").arg(userIds.join(','));
    }
    else if (searchType == "故障类型") {
        // 故障类型搜索 - 模糊匹配
        return QString("fault_type LIKE '%%1%'").arg(searchText);
    }
    else if (searchType == "维修状态") {
        // 维修状态搜索 - 匹配中文"未维修"或"已维修"
        if (searchText == "未维修") {
            return "repair_statu = 0";
        } else if (searchText == "已维修") {
            return "repair_statu = 1";
        } else {
            QMessageBox::warning(const_cast<Repair_info*>(this), "输入错误", "请输入'未维修'或'已维修'");
            return "0=1";
        }
    }

    // 默认返回空条件（显示所有数据）
    return "";
}
