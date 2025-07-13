#include "leave_info.h"
#include "ui_leave_info.h"
#include <QDialog>        // 弹窗
#include <QFormLayout>    // 表单布局
#include <QLineEdit>      // 文本输入
#include <QDateTimeEdit>  // 时间选择
#include <QMessageBox>    // 提示框
#include <QModelIndex>    // 模型索引
#include "sqlmng.h"       // 数据库单例类（需自行实现）
#include "userlogin.h"
#include <QDialogButtonBox>
#include <QSqlQuery>          // 数据库查询



Leave_info::Leave_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Leave_info),
    model(nullptr)
{
    ui->setupUi(this);
    initTableModel();  // 初始化表格
}

Leave_info::~Leave_info()
{
    delete ui;
}
void Leave_info::initTableModel()
{
    Sqlmng* dbMgr = Sqlmng::instance();
    if (!dbMgr || !dbMgr->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库未连接或连接失败！");
        return;
    }

    // 清空旧模型（避免残留数据干扰）
    if (model) {
        model->clear();
    }
    model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({
        "考勤ID", "用户ID", "请假原因", "请假时间", "返回时间", "状态"
    });

    // 重新查询最新数据（关键：确保包含新插入的记录）
    QSqlQuery query(dbMgr->database());
    int currentUserId = getCurrentUserId();
    // 强制重新查询，避免缓存影响
    query.prepare("SELECT attendid, userid, leave_info, leave_time, back_time, leave_status "
                  "FROM attend WHERE userid = :userid ORDER BY attendid DESC"); // 按ID倒序，确保最新记录在最前
    query.bindValue(":userid", currentUserId);
    if (!query.exec()) {
        QMessageBox::critical(this, "加载失败", "查询最新记录失败：\n" + query.lastError().text());
        return;
    }

    // 重新统计数据行数（关键：基于最新查询结果）
    int dataRowCount = 0;
    while (query.next()) {
        for (int col = 0; col < model->columnCount(); ++col) {
            QVariant value;
            switch (col) {
            case 0: value = query.value("attendid"); break;
            case 1: value = query.value("userid"); break;
            case 2: value = query.value("leave_info"); break;
            case 3: value = query.value("leave_time"); break;
            case 4: value = query.value("back_time"); break;
            case 5: value = query.value("leave_status"); break;
            }
            model->setItem(dataRowCount, col, new QStandardItem(value.toString()));
        }
        dataRowCount++; // 逐行累加，确保计数准确
    }

    // 重新添加统计行（基于最新计数）
    if (dataRowCount > 0) {
        QList<QStandardItem*> footerItems;
        QStandardItem *footerItem = new QStandardItem(QString("总计: %1 条考勤记录").arg(dataRowCount));
        footerItem->setData("footer", Qt::UserRole);
        footerItem->setTextAlignment(Qt::AlignRight);
        footerItem->setEditable(false);
        footerItems.append(footerItem);
        for (int col = 1; col < model->columnCount(); ++col) {
            footerItems.append(new QStandardItem(""));
        }
        model->appendRow(footerItems);
    }

    // 修复表格合并逻辑（确保统计行在最后一行）
    ui->tableView->setModel(model);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->resizeColumnsToContents();
    if (dataRowCount > 0) {
        int footerRow = dataRowCount; // 统计行索引 = 数据行数（正确位置）
        ui->tableView->setSpan(footerRow, 0, 1, model->columnCount());
    }
}

void Leave_info::on_pushButton_back_clicked()
{
    // 获取选中行
    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "操作提示", "请选择要销假的记录！");
        return;
    }

    QModelIndex firstRow = selectedRows.first();
    // ↓↓↓ 新增判断：如果是统计行，直接拒绝操作 ↓↓↓
    if (model->item(firstRow.row(), 0)->data(Qt::UserRole) == "footer") {
        QMessageBox::warning(this, "操作错误", "无法对统计行执行此操作！");
        return;
    }
    int attendId = model->data(model->index(firstRow.row(), 0)).toInt(); // attendid 在第0列
    QString status = model->data(model->index(firstRow.row(), 5)).toString(); // leave_status 在第5列
    // 校验状态
    if (status != "请假中") {
        QMessageBox::warning(this, "状态错误", "仅可对「请假中」的记录进行销假！");
        return;
    }

    // 更新状态为“已销假”
    Sqlmng* dbMgr = Sqlmng::instance();
    QSqlQuery query(dbMgr->database());
    query.prepare("UPDATE attend SET leave_status = '已销假' WHERE attendid = :attendid");
    query.bindValue(":attendid", attendId);

    if (query.exec()) {
        QMessageBox::information(this, "销假成功", "销假操作已完成！");
        initTableModel(); // 重新加载数据 + 统计行
    } else {
        QMessageBox::critical(this, "销假失败",
                              "数据库更新失败：\n" + query.lastError().text());
    }
}

void Leave_info::on_pushButton_leave_clicked()
{
    QDialog dialog(this);
    dialog.setWindowTitle("请假申请");

    QLineEdit* leaveReasonEdit = new QLineEdit;
    QDateTimeEdit* leaveTimeEdit = new QDateTimeEdit;
    QDateTimeEdit* backTimeEdit = new QDateTimeEdit;

    leaveTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    backTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    leaveTimeEdit->setDateTime(QDateTime::currentDateTime());
    backTimeEdit->setDateTime(QDateTime::currentDateTime().addDays(1));

    QDialogButtonBox* buttonBox = new QDialogButtonBox();
    buttonBox->addButton(QDialogButtonBox::Ok)->setText("确定");
    buttonBox->addButton(QDialogButtonBox::Cancel)->setText("取消");
    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    QFormLayout* formLayout = new QFormLayout(&dialog);
    formLayout->addRow("请假原因", leaveReasonEdit);
    formLayout->addRow("请假时间", leaveTimeEdit);
    formLayout->addRow("返回时间", backTimeEdit);
    formLayout->addWidget(buttonBox);

    if (dialog.exec() == QDialog::Accepted) {
        QString reason = leaveReasonEdit->text().trimmed();
        int userId = getCurrentUserId();
        if (userId == -1 || reason.isEmpty()) {
            QMessageBox::warning(this, "输入错误", "用户未登录或请假原因为空！");
            return;
        }

        // 插入数据库时增加日志，确认是否成功
        Sqlmng* dbMgr = Sqlmng::instance();
        QSqlQuery query(dbMgr->database());
        query.prepare("INSERT INTO attend (userid, leave_info, leave_time, back_time, leave_status) "
                      "VALUES (:userid, :reason, :leave_time, :back_time, '请假中')");
        query.bindValue(":userid", userId);
        query.bindValue(":reason", reason);
        query.bindValue(":leave_time", leaveTimeEdit->dateTime().toString("yyyy-MM-dd HH:mm"));
        query.bindValue(":back_time", backTimeEdit->dateTime().toString("yyyy-MM-dd HH:mm"));

        if (query.exec()) {
            // 插入成功后，打印新记录ID，确认写入
            qDebug() << "新增请假记录ID：" << query.lastInsertId().toInt();
            QMessageBox::information(this, "提交成功", "请假申请已提交！");
            initTableModel(); // 强制重新加载最新数据
        } else {
            // 插入失败时显示具体错误，方便排查
            QMessageBox::critical(this, "提交失败",
                                "数据库写入失败：\n" + query.lastError().text() +
                                "\nSQL语句：" + query.lastQuery());
        }
    }
}

void Leave_info::on_pushButton_look_clicked()
{
    initTableModel(); // 重新加载数据 + 统计行
    QMessageBox::information(this, "刷新成功", "考勤数据已刷新！");
}
