#include "parking_info.h"
#include "ui_parking_info.h"
#include <add_car.h>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QHeaderView>
#include <QMessageBox>
#include <QDateTime>
#include <QComboBox>

Parking_info::Parking_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Parking_info),
    m_sqlmng(Sqlmng::instance())
{
    ui->setupUi(this);
    setWindowTitle("停车场信息管理");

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

    // 设置输入框占位符
    ui->le_search->setPlaceholderText("输入搜索内容");

    // 初始化搜索条件下拉框 - 将"用户ID"改为"用户名"
    ui->cb_search->addItem("用户名");
    ui->cb_search->addItem("车牌号码");
    ui->cb_search->addItem("车位ID");
    ui->cb_search->addItem("有无充电桩");
    ui->cb_search->addItem("车位大小");
    ui->cb_search->addItem("出租状态");
    ui->cb_search->setCurrentIndex(0);

    // 连接按钮信号
    connect(ui->bt_search, &QPushButton::clicked, this, &Parking_info::on_bt_search_clicked);
    connect(ui->bt_reset, &QPushButton::clicked, this, &Parking_info::on_bt_reset_clicked);

    // 加载数据
    loadDataFromDB();
}

Parking_info::~Parking_info()
{
    delete ui;
}

void Parking_info::initModel()
{
    m_model.clear();
    // 修改表头：将"用户ID"改为"用户名"
    m_model.setHorizontalHeaderLabels(
                QStringList{"车位ID", "用户名", "有无充电桩", "车位大小",
                            "车牌号码", "申请时间", "出租状态", "出租金额"}
                );
}

QString Parking_info::getUsernameByUserid(int userid) const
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

void Parking_info::loadDataFromDB(const QString& filter)
{
    // 获取数据库连接
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        qCritical() << "数据库未打开!";
        QMessageBox::critical(this, "数据库错误", "无法连接数据库");
        return;
    }

    // 准备查询
    QSqlQuery query(db);
    QString sql = "SELECT parkingid, userid, type, size, carnumber, "
                  "apply_time, status, hire_money FROM parking";

    // 添加过滤条件
    if (!filter.isEmpty()) {
        sql += " WHERE " + filter;
    }

    qDebug() << "执行SQL:" << sql;

    if (!query.exec(sql)) {
        qCritical() << "查询失败:" << query.lastError().text();
        QMessageBox::critical(this, "查询错误", "无法获取停车信息: " + query.lastError().text());
        return;
    }

    // 清除旧数据（保留表头）
    m_model.removeRows(0, m_model.rowCount());

    // 填充数据
    int rowCount = 0;
    while (query.next()) {
        QList<QStandardItem*> rowItems;

        // 遍历所有字段
        for (int col = 0; col < 8; ++col) {
            QVariant value = query.value(col);
            QString displayText;

            // 特殊处理某些字段
            switch (col) {
            case 0: // 车位ID
                displayText = value.isNull() ? "" : value.toString();
                break;

            case 1: // 用户ID -> 改为显示用户名
                if (value.isNull()) {
                    displayText = "";
                } else {
                    // 使用userid查询username
                    displayText = getUsernameByUserid(value.toInt());
                }
                break;

            case 2: // 有无充电桩 (type字段)
                if (value.isNull()) {
                    displayText = "";
                } else {
                    displayText = value.toInt() == 1 ? "有" : "无";
                }
                break;

            case 3: // 车位大小
                displayText = value.toString();
                break;

            case 4: // 车牌号码
                displayText = value.isNull() ? "" : value.toString();
                break;

            case 5: // 申请时间
                if (value.isNull()) {
                    displayText = "";
                } else {
                    // 转换日期时间格式
                    QDateTime applyTime = QDateTime::fromString(value.toString(), "yyyy-MM-dd HH:mm:ss");
                    displayText = applyTime.toString("yyyy/MM/dd HH:mm");
                }
                break;

            case 6: // 出租状态 (status字段)
                if (value.isNull()) {
                    displayText = "";
                } else {
                    displayText = value.toInt() == 1 ? "已出租" : "未出租";
                }
                break;

            case 7: // 出租金额
                if (value.isNull() || value.toDouble() == 0.0) {
                    displayText = "";
                } else {
                    displayText = QString("¥%1").arg(value.toDouble(), 0, 'f', 2);
                }
                break;

            default:
                displayText = value.toString();
            }

            QStandardItem *item = new QStandardItem(displayText);
            item->setTextAlignment(Qt::AlignCenter);
            item->setEditable(false);
            rowItems.append(item);
        }

        m_model.appendRow(rowItems);
        rowCount++;
    }

    qDebug() << "成功加载" << rowCount << "条停车信息";

    // 添加统计信息
    if (rowCount > 0) {
        QList<QStandardItem*> footerItems;
        QStandardItem *footerItem = new QStandardItem(QString("总计: %1 条记录").arg(rowCount));
        footerItem->setData("footer", Qt::UserRole);
        footerItem->setTextAlignment(Qt::AlignRight);
        footerItem->setEditable(false);
        footerItems.append(footerItem);

        for (int i = 1; i < 8; i++) {
            QStandardItem *emptyItem = new QStandardItem("");
            emptyItem->setEditable(false);
            footerItems.append(emptyItem);
        }

        m_model.appendRow(footerItems);
        ui->tableView->setSpan(m_model.rowCount() - 1, 0, 1, 8);
    }
}

void Parking_info::refreshData()
{
    qDebug() << "刷新停车信息数据...";
    loadDataFromDB(buildSearchFilter());
}

void Parking_info::showEvent(QShowEvent *event)
{
    refreshData();
    QWidget::showEvent(event);
}

void Parking_info::on_bt_addcar_clicked()
{
    Add_car dialog(this);
    dialog.setWindowTitle("添加车位信息");

    if (dialog.exec() == QDialog::Accepted) {
        QString carSize = dialog.getCarSize();
        bool hasCharger = dialog.getChargingStatus();
        double hireMoney = dialog.getHireMoney();

        // 添加到数据库
        QSqlDatabase db = m_sqlmng->database();
        if (!db.isOpen()) {
            QMessageBox::critical(this, "错误", "数据库连接失败");
            return;
        }

        // 使用事务确保数据一致性
        db.transaction();

        QSqlQuery query(db);
        query.prepare("INSERT INTO parking (size, type, hire_money, apply_time, status) "
                      "VALUES (:size, :type, :hire_money, :apply_time, :status)");

        // 绑定值
        query.bindValue(":size", carSize);
        query.bindValue(":type", hasCharger ? 1 : 0);
        query.bindValue(":hire_money", hireMoney);
        query.bindValue(":apply_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        query.bindValue(":status", 0); // 默认未出租

        // 设置空值字段
        query.bindValue(":userid", QVariant(QVariant::Int));
        query.bindValue(":carnumber", QVariant(QVariant::String));

        if (!query.exec()) {
            db.rollback();
            QMessageBox::critical(this, "错误", "添加车位信息失败: " + query.lastError().text());
        } else {
            if (!db.commit()) {
                QMessageBox::critical(this, "错误", "提交事务失败");
            } else {
                QMessageBox::information(this, "成功", "车位信息添加成功");
                refreshData();
            }
        }
    }
}

void Parking_info::on_bt_cancelcar_clicked()
{
    // 获取当前选中的行
    QModelIndexList selectedIndexes = ui->tableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "删除车位", "请先选择一个车位!");
        return;
    }

    int row = selectedIndexes.first().row();

    // 检查是否是统计行
    QStandardItem *item = m_model.item(row, 0);
    if (item && item->data(Qt::UserRole).toString() == "footer") {
        QMessageBox::warning(this, "删除失败", "不能删除统计行!");
        return;
    }

    // 获取车位ID
    QString parkingId = m_model.item(row, 0)->text();

    // 确认对话框
    if (QMessageBox::question(this, "确认删除",
                                "确定要删除车位ID: " + parkingId + " 吗?",
                                QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) {
        return;
    }

    // 从数据库删除
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }

    db.transaction();
    QSqlQuery query(db);
    query.prepare("DELETE FROM parking WHERE parkingid = :id");
    query.bindValue(":id", parkingId.toInt());

    if (!query.exec()) {
        db.rollback();
        // 外键约束错误处理
        if (query.lastError().text().contains("foreign key constraint", Qt::CaseInsensitive)) {
            QMessageBox::critical(this, "错误", "该车位已被使用，无法删除!\n请先解除相关绑定");
        } else {
            QMessageBox::critical(this, "错误", "删除失败: " + query.lastError().text());
        }
    } else {
        if (query.numRowsAffected() > 0) {
            db.commit();
            QMessageBox::information(this, "成功", "车位删除成功");
            refreshData();
        } else {
            db.rollback();
            QMessageBox::warning(this, "警告", "未找到指定的车位记录");
        }
    }
}

void Parking_info::on_bt_search_clicked()
{
    QString filter = buildSearchFilter();
    loadDataFromDB(filter);
}

QString Parking_info::buildSearchFilter() const
{
    QString searchText = ui->le_search->text().trimmed();
    if (searchText.isEmpty()) {
        return "";
    }

    // 获取当前选择的搜索类型
    QString searchType = ui->cb_search->currentText();

    if (searchType == "用户名") {
        // 用户名搜索 - 需要先查询用户ID
        QSqlDatabase db = m_sqlmng->database();
        if (!db.isOpen()) {
            return "0=1"; // 返回不可能的条件
        }

        QSqlQuery query(db);
        query.prepare("SELECT userid FROM users WHERE username LIKE :username");
        query.bindValue(":username", "%" + searchText + "%");

        if (!query.exec()) {
            return "0=1";
        }

        QStringList userIds;
        while (query.next()) {
            userIds.append(query.value(0).toString());
        }

        if (userIds.isEmpty()) {
            return "0=1";
        }

        return QString("userid IN (%1)").arg(userIds.join(','));
    }
    else if (searchType == "车牌号码") {
        return QString("carnumber LIKE '%%1%'").arg(searchText);
    }
    else if (searchType == "车位ID") {
        bool isNumeric;
        int parkingId = searchText.toInt(&isNumeric);
        return isNumeric ? QString("parkingid = %1").arg(parkingId) : "0=1";
    }
    else if (searchType == "有无充电桩") {
        if (searchText == "有") return "type = 1";
        else if (searchText == "无") return "type = 0";
        else return "0=1";
    }
    else if (searchType == "车位大小") {
        return QString("size LIKE '%%1%'").arg(searchText);
    }
    else if (searchType == "出租状态") {
        if (searchText == "已出租") return "status = 1";
        else if (searchText == "未出租") return "status = 0";
        else return "0=1";
    }

    return "";
}

void Parking_info::on_bt_reset_clicked()
{
    ui->le_search->clear();
    ui->cb_search->setCurrentIndex(0);
    loadDataFromDB("");
}

void Parking_info::on_bt_rent_clicked()
{
    // 获取当前选中的行
    QModelIndexList selectedIndexes = ui->tableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "出租车位", "请先选择一个车位!");
        return;
    }

    int row = selectedIndexes.first().row();

    // 检查是否是统计行
    QStandardItem *item = m_model.item(row, 0);
    if (item && item->data(Qt::UserRole).toString() == "footer") {
        QMessageBox::warning(this, "操作失败", "不能操作统计行!");
        return;
    }

    // 获取车位ID
    QString parkingId = m_model.item(row, 0)->text();

    // 检查当前状态是否为未出租
    QStandardItem *statusItem = m_model.item(row, 6);
    if (!statusItem || statusItem->text() != "未出租") {
        QMessageBox::warning(this, "操作失败", "只能出租状态为'未出租'的车位!");
        return;
    }

    // 确认对话框
    if (QMessageBox::question(this, "确认出租",
                            "确定要将车位ID: " + parkingId + " 设置为已出租吗?",
                            QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) {
        return;
    }

    // 更新数据库
    QSqlDatabase db = m_sqlmng->database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }

    db.transaction();
    QSqlQuery query(db);
    query.prepare("UPDATE parking SET status = 1 WHERE parkingid = :id");
    query.bindValue(":id", parkingId.toInt());

    if (!query.exec()) {
        db.rollback();
        QMessageBox::critical(this, "错误", "更新车位状态失败: " + query.lastError().text());
    } else {
        if (query.numRowsAffected() > 0) {
            db.commit();
            statusItem->setText("已出租");
            QMessageBox::information(this, "成功", "车位已成功设置为已出租");
        } else {
            db.rollback();
            QMessageBox::warning(this, "警告", "未找到指定的车位记录");
        }
    }
}
