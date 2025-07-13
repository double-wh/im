
/*#include "attend_info.h"
#include "ui_attend_info.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDateTime>
#include "sqlmng.h"
#include <QSqlRecord>
#include <QDebug> // 添加调试输出支持
#include<QScrollBar>
#include<QTimer>

Attend_info::Attend_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Attend_info),
    model(nullptr)
{
    ui->setupUi(this);
    this->setWindowTitle("出勤信息管理");

    // 获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();

    // 检查数据库连接
    if (!sqlManager || !sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接失败");
        return;
    }

    // 初始化出勤模型
    model = new QSqlTableModel(this, sqlManager->database());
    model->setTable("attend");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 先执行select()确保字段信息加载
    model->select();

    // 设置表头映射 - 只包含要求的四个字段
    model->setHeaderData(model->fieldIndex("attendid"), Qt::Horizontal, "出勤ID");
    model->setHeaderData(model->fieldIndex("userid"), Qt::Horizontal, "用户名");
    model->setHeaderData(model->fieldIndex("attend_time"), Qt::Horizontal, "上班时间");
    model->setHeaderData(model->fieldIndex("oattend_time"), Qt::Horizontal, "下班时间");

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    // 刷新表格数据（包含列隐藏）
    refreshTable();
}

Attend_info::~Attend_info()
{
    delete ui;
    if (model) {
        delete model;
    }
}

// 刷新表格数据
void Attend_info::refreshTable()
{
    // 保存当前滚动位置
    int scrollPos = ui->tableView->verticalScrollBar()->value();

    model->setFilter("");
    if (!model->select()) {
        qDebug() << "刷新数据失败:" << model->lastError().text();
        QMessageBox::critical(this, "错误", "刷新数据失败:\n" + model->lastError().text());
    }
    hideUnwantedColumns();  // 隐藏不需要的列
    ui->tableView->resizeColumnsToContents();

    // 恢复滚动位置
    ui->tableView->verticalScrollBar()->setValue(scrollPos);
}

// 隐藏不需要的列
void Attend_info::hideUnwantedColumns()
{
    // 允许显示的字段白名单
    const QStringList visibleFields = {
        "attendid", "userid", "attend_time", "oattend_time"
    };

    for (int col = 0; col < model->columnCount(); ++col) {
        QString fieldName = model->record().fieldName(col);
        ui->tableView->setColumnHidden(col, !visibleFields.contains(fieldName));
    }
}

void Attend_info::on_bt_attend_clicked()
{
    // 获取当前选中行
    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择一条记录！");
        return;
    }

    int row = selectedRows.first().row();
    QSqlRecord record = model->record(row);

    // 检查是否已打卡
    if (!record.value("attend_time").isNull()) {
        QMessageBox::information(this, "提示", "该用户已打过上班卡！");
        return;
    }

    // 设置当前时间为上班时间
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    model->setData(model->index(row, model->fieldIndex("attend_time")), currentTime);

    // 提交到数据库
    if (model->submitAll()) {
        // 提交后立即刷新
        refreshTable();
        QMessageBox::information(this, "成功", "上班打卡成功！");
    } else {
        QMessageBox::critical(this, "错误", "打卡失败:\n" + model->lastError().text());
        model->revertAll();
    }
}

void Attend_info::on_bt_oattend_clicked()
{
    // 获取当前选中行
    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择一条记录！");
        return;
    }

    int row = selectedRows.first().row();
    QSqlRecord record = model->record(row);

    // 检查是否已打下班卡
    if (!record.value("oattend_time").isNull()) {
        QMessageBox::information(this, "提示", "该用户已打过下班卡！");
        return;
    }

    // 检查是否打过上班卡
    if (record.value("attend_time").isNull()) {
        QMessageBox::warning(this, "警告", "请先打上班卡！");
        return;
    }

    // 设置当前时间为下班时间
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    model->setData(model->index(row, model->fieldIndex("oattend_time")), currentTime);

    // 提交到数据库
    if (model->submitAll()) {
        // 提交后立即刷新
        refreshTable();
        QMessageBox::information(this, "成功", "下班打卡成功！");
    } else {
        QMessageBox::critical(this, "错误", "打卡失败:\n" + model->lastError().text());
        model->revertAll();
    }
}

// 刷新按钮点击事件 - 已实现功能
void Attend_info::on_bt_refresh_clicked()
{
    // 添加状态提示
    ui->statusLabel->setText("正在刷新数据...");
    qApp->processEvents(); // 立即更新UI

    // 执行刷新操作
    refreshTable();

    // 更新状态提示
    ui->statusLabel->setText("数据已刷新");
    QTimer::singleShot(2000, [this]() { ui->statusLabel->clear(); }); // 2秒后清除提示

    QMessageBox::information(this, "刷新成功", "数据已刷新！");
}
*/
#include "attend_info.h"
#include "ui_attend_info.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDateTime>
#include "sqlmng.h"
#include <QSqlRecord>
#include <QDebug>
#include <QScrollBar>
#include <QTimer>

Attend_info::Attend_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Attend_info),
    model(nullptr)
{
    ui->setupUi(this);
    this->setWindowTitle("出勤信息管理");

    // 获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();

    // 检查数据库连接
    if (!sqlManager || !sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接失败");
        return;
    }

    // 初始化出勤模型
    model = new QSqlTableModel(this, sqlManager->database());
    model->setTable("attend");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 先执行select()确保字段信息加载
    model->select();

    // 设置表头映射 - 只包含要求的四个字段
    model->setHeaderData(model->fieldIndex("attendid"), Qt::Horizontal, "出勤ID");
    model->setHeaderData(model->fieldIndex("userid"), Qt::Horizontal, "用户名");
    model->setHeaderData(model->fieldIndex("attend_time"), Qt::Horizontal, "上班时间");
    model->setHeaderData(model->fieldIndex("oattend_time"), Qt::Horizontal, "下班时间");

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    // 刷新表格数据（包含列隐藏）
    refreshTable();
}

Attend_info::~Attend_info()
{
    delete ui;
    if (model) {
        delete model;
    }
}

// 根据userid获取用户名
QString Attend_info::getUsernameByUserid(int userid) const
{
    if (userid == 0) {
        return "";
    }

    QSqlDatabase db = Sqlmng::instance()->database();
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

// 刷新表格数据
void Attend_info::refreshTable()
{
    // 保存当前滚动位置
    int scrollPos = ui->tableView->verticalScrollBar()->value();

    model->setFilter("");
    if (!model->select()) {
        qDebug() << "刷新数据失败:" << model->lastError().text();
        QMessageBox::critical(this, "错误", "刷新数据失败:\n" + model->lastError().text());
    }

    // 将userid转换为username
    for (int row = 0; row < model->rowCount(); ++row) {
        int userid = model->record(row).value("userid").toInt();
        QString username = getUsernameByUserid(userid);
        model->setData(model->index(row, model->fieldIndex("userid")), username);
    }

    hideUnwantedColumns();  // 隐藏不需要的列
    ui->tableView->resizeColumnsToContents();

    // 恢复滚动位置
    ui->tableView->verticalScrollBar()->setValue(scrollPos);
}

// 隐藏不需要的列
void Attend_info::hideUnwantedColumns()
{
    // 允许显示的字段白名单
    const QStringList visibleFields = {
        "attendid", "userid", "attend_time", "oattend_time"
    };

    for (int col = 0; col < model->columnCount(); ++col) {
        QString fieldName = model->record().fieldName(col);
        ui->tableView->setColumnHidden(col, !visibleFields.contains(fieldName));
    }
}

void Attend_info::on_bt_attend_clicked()
{
    // 获取当前选中行
    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择一条记录！");
        return;
    }

    int row = selectedRows.first().row();
    QSqlRecord record = model->record(row);

    // 检查是否已打卡
    if (!record.value("attend_time").isNull()) {
        QMessageBox::information(this, "提示", "该用户已打过上班卡！");
        return;
    }

    // 设置当前时间为上班时间
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    model->setData(model->index(row, model->fieldIndex("attend_time")), currentTime);

    // 提交到数据库
    if (model->submitAll()) {
        // 提交后立即刷新
        refreshTable();
        QMessageBox::information(this, "成功", "上班打卡成功！");
    } else {
        QMessageBox::critical(this, "错误", "打卡失败:\n" + model->lastError().text());
        model->revertAll();
    }
}

void Attend_info::on_bt_oattend_clicked()
{
    // 获取当前选中行
    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择一条记录！");
        return;
    }

    int row = selectedRows.first().row();
    QSqlRecord record = model->record(row);

    // 检查是否已打下班卡
    if (!record.value("oattend_time").isNull()) {
        QMessageBox::information(this, "提示", "该用户已打过下班卡！");
        return;
    }

    // 检查是否打过上班卡
    if (record.value("attend_time").isNull()) {
        QMessageBox::warning(this, "警告", "请先打上班卡！");
        return;
    }

    // 设置当前时间为下班时间
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    model->setData(model->index(row, model->fieldIndex("oattend_time")), currentTime);

    // 提交到数据库
    if (model->submitAll()) {
        // 提交后立即刷新
        refreshTable();
        QMessageBox::information(this, "成功", "下班打卡成功！");
    } else {
        QMessageBox::critical(this, "错误", "打卡失败:\n" + model->lastError().text());
        model->revertAll();
    }
}

// 刷新按钮点击事件
void Attend_info::on_bt_refresh_clicked()
{
    // 添加状态提示
    ui->statusLabel->setText("正在刷新数据...");
    qApp->processEvents(); // 立即更新UI

    // 执行刷新操作
    refreshTable();

    // 更新状态提示
    ui->statusLabel->setText("数据已刷新");
    QTimer::singleShot(2000, [this]() { ui->statusLabel->clear(); }); // 2秒后清除提示

    QMessageBox::information(this, "刷新成功", "数据已刷新！");
}
