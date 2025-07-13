#include "manager_kaoqin.h"
#include "ui_manager_kaoqin.h"
#include <QMessageBox>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QInputDialog>
#include "sqlmng.h"

manager_kaoqin::manager_kaoqin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::manager_kaoqin),
    kaoqinModel(new QStandardItemModel(this)),
    currentFilter("")
{
    ui->setupUi(this);
    this->setWindowTitle("物业管理系统 - 考勤管理");
    initUI();
    setupConnections();
    loadKaoqinData();
}

manager_kaoqin::~manager_kaoqin()
{
    delete ui;
}

void manager_kaoqin::initUI()
{
    // 设置考勤表头
    kaoqinModel->setHorizontalHeaderLabels({
        "考勤ID",
        "用户ID",
        "考勤时间",
        "原定考勤时间",
        "请假事由",
        "请假时间",
        "返岗时间",
        "请假状态",
        "更新时间"
    });

    ui->tableView->setModel(kaoqinModel);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);

    // 设置搜索框提示文本
    ui->searchLineEdit->setPlaceholderText("搜索考勤id、用户ID、事由或状态");
}

void manager_kaoqin::setupConnections()
{
    connect(ui->searchButton, &QPushButton::clicked, this, &manager_kaoqin::onSearch);
    connect(ui->resetButton, &QPushButton::clicked, this, &manager_kaoqin::onResetSearch);
}

void manager_kaoqin::loadKaoqinData()
{
    Sqlmng* sqlManager = Sqlmng::instance();

    if (!sqlManager || !sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误",
                             "数据库连接失败:\n" + sqlManager->database().lastError().text());
        return;
    }



    // 清除旧数据
    kaoqinModel->removeRows(0, kaoqinModel->rowCount());

    // 构建SQL查询语句
    QString sql = "SELECT "
                  "attendid, userid, attend_time, oattend_time, "
                  "leave_info, leave_time, back_time, leave_status, update_time "
                  "FROM attend";

    // 添加搜索条件
    if (!currentFilter.isEmpty()) {
        sql += " WHERE attendid LIKE :filter "
                " OR userid LIKE :filter "
               " OR leave_info LIKE :filter "
               " OR leave_status LIKE :filter";
    }

    sql += " ORDER BY update_time DESC";  // 添加排序

    QSqlQuery query(sqlManager->database());

    // 准备查询
    if (!query.prepare(sql)) {
        QMessageBox::warning(this, "查询错误",
                            "准备查询失败:\n" + query.lastError().text());
        return;
    }

    // 绑定参数
    if (!currentFilter.isEmpty()) {
        QString filterPattern = "%" + currentFilter + "%";
        query.bindValue(":filter", filterPattern);
    }

    // 执行查询
    if (!query.exec()) {
        QMessageBox::warning(this, "查询错误",
                            "获取考勤数据失败:\n" + query.lastError().text());
        return;
    }

    while (query.next()) {
        int row = kaoqinModel->rowCount();
        kaoqinModel->insertRow(row);

        // 考勤ID
        kaoqinModel->setItem(row, 0, new QStandardItem(query.value("attendid").toString()));

        // 用户ID
        kaoqinModel->setItem(row, 1, new QStandardItem(query.value("userid").toString()));

        // 实际考勤时间
        QDateTime attendTime = query.value("attend_time").toDateTime();
        QString attendStr = attendTime.isValid() ?
                          attendTime.toString("yyyy-MM-dd HH:mm") :
                          "未记录";
        kaoqinModel->setItem(row, 2, new QStandardItem(attendStr));

        // 原定考勤时间
        QDateTime oattendTime = query.value("oattend_time").toDateTime();
        QString oattendStr = oattendTime.isValid() ?
                           oattendTime.toString("yyyy-MM-dd HH:mm") :
                           "未设置";
        kaoqinModel->setItem(row, 3, new QStandardItem(oattendStr));

        // 请假事由
        QString leaveInfo = query.value("leave_info").toString();
        kaoqinModel->setItem(row, 4, new QStandardItem(leaveInfo.isEmpty() ? "无" : leaveInfo));

        // 请假时间
        QDateTime leaveTime = query.value("leave_time").toDateTime();
        QString leaveStr = leaveTime.isValid() ?
                         leaveTime.toString("yyyy-MM-dd HH:mm") :
                         "未请假";
        kaoqinModel->setItem(row, 5, new QStandardItem(leaveStr));

        // 返岗时间
        QDateTime backTime = query.value("back_time").toDateTime();
        QString backStr = backTime.isValid() ?
                        backTime.toString("yyyy-MM-dd HH:mm") :
                        "未记录";
        kaoqinModel->setItem(row, 6, new QStandardItem(backStr));

        // 请假状态
        QString status = query.value("leave_status").toString();
        if (status.isEmpty()) status = "正常";

        QStandardItem *statusItem = new QStandardItem(status);
        if (status == "未批准") {
            statusItem->setForeground(Qt::blue);
        } else if (status == "已批准") {
            statusItem->setForeground(Qt::darkGreen);
        } else if (status == "已拒绝") {
            statusItem->setForeground(Qt::red);
        }
        kaoqinModel->setItem(row, 7, statusItem);

        // 更新时间
        QDateTime updateTime = query.value("update_time").toDateTime();
        QString updateStr = updateTime.isValid() ?
                          updateTime.toString("yyyy-MM-dd HH:mm") :
                          "未更新";
        kaoqinModel->setItem(row, 8, new QStandardItem(updateStr));
    }

    // 自动调整列宽
    ui->tableView->resizeColumnsToContents();
}

// 执行搜索
void manager_kaoqin::onSearch()
{
    currentFilter = ui->searchLineEdit->text().trimmed();
    loadKaoqinData();
}

// 重置搜索
void manager_kaoqin::onResetSearch()
{
    ui->searchLineEdit->clear();
    currentFilter = "";
    loadKaoqinData();
}
