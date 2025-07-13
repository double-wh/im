#include "manager_pijia.h"
#include "ui_manager_pijia.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QInputDialog>
#include <QDateTime>
#include "sqlmng.h"

manager_pijia::manager_pijia(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::manager_pijia),
    pijiaModel(new QStandardItemModel(this))
{
    ui->setupUi(this);
    this->setWindowTitle("批假管理");
    initUI();
    setupConnections();
    loadPijiaData();
}

manager_pijia::~manager_pijia()
{
    delete ui;
}

void manager_pijia::initUI()
{
    // 设置表头，根据您的表结构调整
    pijiaModel->setHorizontalHeaderLabels({
        "请假ID", "用户ID", "事由", "请假时间", "返回时间", "状态"
    });

    ui->tableView->setModel(pijiaModel);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 设置按钮样式
    ui->btn_approve->setStyleSheet("background-color: #4CAF50; color: white;");
    ui->btn_reject->setStyleSheet("background-color: #F44336; color: white;");
}

void manager_pijia::setupConnections()
{
    connect(ui->btn_approve, &QPushButton::clicked, this, &manager_pijia::onApprove);
    connect(ui->btn_reject, &QPushButton::clicked, this, &manager_pijia::onReject);
}

void manager_pijia::loadPijiaData()
{
    pijiaModel->removeRows(0, pijiaModel->rowCount());

    Sqlmng* sqlManager = Sqlmng::instance();

    if (!sqlManager || !sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }

    QSqlQuery query(sqlManager->database());
    if (!query.exec("SELECT attendid, userid, leave_info, leave_time, back_time, leave_status "
                   "FROM attend ORDER BY leave_time DESC")) {
        QMessageBox::warning(this, "错误", "查询失败:\n" + query.lastError().text());
        return;
    }

    while (query.next()) {
        int row = pijiaModel->rowCount();
        pijiaModel->insertRow(row);

        QString attendId = query.value("attendid").toString();
        QString userId = query.value("userid").toString();
        QString leaveInfo = query.value("leave_info").toString();
        QString leaveStatus = query.value("leave_status").toString();

        // 请假时间处理
        QDateTime leaveTime = query.value("leave_time").toDateTime();
        QString leaveStr = leaveTime.toString("yyyy-MM-dd hh:mm");

        // 返回时间处理
        QDateTime backTime = query.value("back_time").toDateTime();
        QString backStr = backTime.toString("yyyy-MM-dd hh:mm");

        // 创建表项
        pijiaModel->setItem(row, 0, new QStandardItem(attendId));
        pijiaModel->setItem(row, 1, new QStandardItem(userId));
        pijiaModel->setItem(row, 2, new QStandardItem(leaveInfo));
        pijiaModel->setItem(row, 3, new QStandardItem(leaveStr));
        pijiaModel->setItem(row, 4, new QStandardItem(backStr));

        // 状态项（带颜色）
        QStandardItem *statusItem = new QStandardItem(leaveStatus);
        if (leaveStatus == "未批准") {
            statusItem->setForeground(QBrush(Qt::blue));
        } else if (leaveStatus == "已批准") {
            statusItem->setForeground(QBrush(Qt::darkGreen));
        } else if (leaveStatus == "已拒绝") {
            statusItem->setForeground(QBrush(Qt::red));
        }
        pijiaModel->setItem(row, 5, statusItem);
    }

    ui->tableView->resizeColumnsToContents();
}

void manager_pijia::updateLeaveStatus(const QString& attendId, const QString &status)
{
    Sqlmng* sqlManager = Sqlmng::instance();

    if (!sqlManager || !sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }

    QSqlQuery query(sqlManager->database());
    query.prepare("UPDATE attend SET leave_status = :status, update_time = CURRENT_TIMESTAMP WHERE attendid = :id");
    query.bindValue(":status", status);
    query.bindValue(":id", attendId);

    if (!query.exec()) {
        QMessageBox::critical(this, "错误", "更新状态失败:\n" + query.lastError().text());
        return;
    }

    // 刷新数据
    loadPijiaData();

    // 查找并高亮显示更新后的行
    for (int i = 0; i < pijiaModel->rowCount(); ++i) {
        if (pijiaModel->item(i, 0)->text() == attendId) {
            ui->tableView->selectRow(i);
            ui->tableView->scrollTo(pijiaModel->index(i, 0));
            break;
        }
    }

    QMessageBox::information(this, "成功", QString("请假申请已%1").arg(status));
}

void manager_pijia::onApprove()
{
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "提示", "请选择一条记录");
        return;
    }

    int row = selected.first().row();
    QString attendId = pijiaModel->item(row, 0)->text();
    QString status = pijiaModel->item(row, 5)->text();

    if (status == "已批准") {
        QMessageBox::information(this, "提示", "该申请已批准");
        return;
    }

    if (status == "已拒绝") {
        if (QMessageBox::question(this, "确认", "该申请已被拒绝，确定要重新批准吗?") != QMessageBox::Yes) {
            return;
        }
    }

    if (QMessageBox::question(this, "确认", "确定批准此请假申请?") == QMessageBox::Yes) {
        updateLeaveStatus(attendId, "已批准");
    }
}

void manager_pijia::onReject()
{
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "提示", "请选择一条记录");
        return;
    }

    int row = selected.first().row();
    QString attendId = pijiaModel->item(row, 0)->text();
    QString status = pijiaModel->item(row, 5)->text();

    if (status == "已拒绝") {
        QMessageBox::information(this, "提示", "该申请已拒绝");
        return;
    }

    if (status == "已批准") {
        if (QMessageBox::question(this, "确认", "该申请已批准，确定要拒绝吗?") != QMessageBox::Yes) {
            return;
        }
    }

    if (QMessageBox::question(this, "确认", "确定拒绝此请假申请?") == QMessageBox::Yes) {
        updateLeaveStatus(attendId, "已拒绝");
    }
}
