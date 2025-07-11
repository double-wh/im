#include "manager_kaoqin.h"
#include "ui_manager_kaoqin.h"
#include <QDebug>

manager_kaoqin::manager_kaoqin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::manager_kaoqin),
    m_addattend(this)
{
    ui->setupUi(this);

    // 设置表格属性
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);

    // 初始化指针
    P_SQLQueryModel = nullptr;
    P_ItemSelectionModel = nullptr;
    // 自动连接并显示数据库（修改此处指定您的数据库路径）
    connectDatabase();
    connect(&m_addattend, &add_attend::dataSavedSuccessfully, this, &manager_kaoqin::updateTableData);

}

manager_kaoqin::~manager_kaoqin()
{
    delete ui;
}

// 自动连接数据库函数
void manager_kaoqin::connectDatabase()
{
    Sqlmng* sqlManager = Sqlmng::instance();
    if (!sqlManager->database().isOpen()) {
        QString errorMsg = "数据库连接未打开！错误信息：";
        errorMsg += sqlManager->database().lastError().text();

        qDebug() << "Database error:" << errorMsg;
        QMessageBox::critical(this, "数据库错误", errorMsg);
        return;
    }

    qDebug() << "数据库打开成功";

    // 加载表格数据
    OpenSQLiteTableFunc();
}

void manager_kaoqin::OpenSQLiteTableFunc()
{
    Sqlmng* sqlManager = Sqlmng::instance();
    // 确保数据库已打开
    if (!sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "错误", "数据库未打开！");
        return;
    }

    // 创建新的查询模型（如果不存在）
    if (P_SQLQueryModel == nullptr) {
        P_SQLQueryModel = new QSqlQueryModel(this);
    }

    // 创建新的选择模型（如果不存在）
    if (P_ItemSelectionModel == nullptr) {
        P_ItemSelectionModel = new QItemSelectionModel(P_SQLQueryModel);
    }

    // 执行查询（使用数据库连接对象）
    P_SQLQueryModel->setQuery("SELECT id,姓名,打卡时间,下班时间,请假原因,请假时间,销假时间,请假状态,修改时间 FROM attend", SQLiteDBObject);

    // 检查查询是否成功
    if (P_SQLQueryModel->lastError().isValid()) {
        qDebug() << "SQL Error:" << P_SQLQueryModel->lastError().text();
        QMessageBox::critical(this, "查询错误", "SQL错误: " + P_SQLQueryModel->lastError().text());

        // 显示可用表名帮助调试
        QStringList tables = SQLiteDBObject.tables();
        QString tableList = "数据库中的表:\n";
        foreach (QString table, tables) {
            tableList += "- " + table + "\n";
        }
        QMessageBox::information(this, "数据库结构", tableList);
        return;
    }

    // 检查是否有数据
    if (P_SQLQueryModel->rowCount() == 0) {
        QMessageBox::information(this, "信息", "表中没有数据");
    }

    // 设置表头
    P_SQLQueryModel->setHeaderData(0, Qt::Horizontal, "id");
    P_SQLQueryModel->setHeaderData(1, Qt::Horizontal, "姓名");
    P_SQLQueryModel->setHeaderData(2, Qt::Horizontal, "打卡时间");
    P_SQLQueryModel->setHeaderData(3, Qt::Horizontal, "下班时间");
    P_SQLQueryModel->setHeaderData(4, Qt::Horizontal, "请假原因");
    P_SQLQueryModel->setHeaderData(5, Qt::Horizontal, "请假时间");
    P_SQLQueryModel->setHeaderData(6, Qt::Horizontal, "销假时间");
    P_SQLQueryModel->setHeaderData(7, Qt::Horizontal, "批假状态");
    P_SQLQueryModel->setHeaderData(8, Qt::Horizontal, "修改时间");

    // 设置模型和选择模型
    ui->tableView->setModel(P_SQLQueryModel);
    ui->tableView->setSelectionModel(P_ItemSelectionModel);

    // 调整列宽
    ui->tableView->resizeColumnsToContents();

    qDebug() << "数据加载成功，行数:" << P_SQLQueryModel->rowCount();
}
void manager_kaoqin::updateTableData()
{
    // 重新执行查询，刷新数据
    OpenSQLiteTableFunc();
}

void manager_kaoqin::on_btn_add_clicked()
{
    m_addattend.exec();
}
void manager_kaoqin::on_btn_delete_clicked()
{
    // 获取选中的行
    QModelIndexList selectedRows = ui->tableView->selectionModel()->selectedRows();
    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选中一行数据！");
        return;
    }

    // 获取选中行的id（主键，第0列）
    int id = selectedRows.first().siblingAtColumn(0).data().toInt();

    // 确认删除
    if (QMessageBox::question(this, "确认删除",
                              QString("确定要删除ID为%1的记录吗？").arg(id),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    // 执行删除SQL
    QSqlQuery query(m_sqlmng->database());
    query.prepare("DELETE FROM attend WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        QMessageBox::critical(this, "删除失败", "错误信息：" + query.lastError().text());
        return;
    }

    // 刷新表格
    updateTableData();
    QMessageBox::information(this, "成功", "记录已删除！");
}
// manager_kaoqin.cpp

