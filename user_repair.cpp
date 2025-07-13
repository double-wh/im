#include "user_repair.h"
#include "ui_user_repair.h"
#include "sqlmng.h"
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QMessageBox>

user_repair::user_repair(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::user_repair)
    , model(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("智慧小区系统——业主");

    // 1. 初始化数据库连接
    Sqlmng* sqlManager = Sqlmng::instance();
    QSqlDatabase db = sqlManager->database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败：" + db.lastError().text());
        return;
    }

    // 2. 初始化 model 并绑定数据表
    model = new QSqlTableModel(this, db);
    model->setTable("repair");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 3. 设置表头中文显示
    model->setHeaderData(model->fieldIndex("repairid"), Qt::Horizontal, "维修单号");
    model->setHeaderData(model->fieldIndex("fault_type"), Qt::Horizontal, "故障类型");
    model->setHeaderData(model->fieldIndex("repair_statu"), Qt::Horizontal, "维修进度");
    // 新增评价相关列的表头
    model->setHeaderData(model->fieldIndex("quality"), Qt::Horizontal, "维修质量");
    model->setHeaderData(model->fieldIndex("service"), Qt::Horizontal, "服务态度");
    model->setHeaderData(model->fieldIndex("efficiency"), Qt::Horizontal, "维修效率");
    model->setHeaderData(model->fieldIndex("advice"), Qt::Horizontal, "其他建议");

    // 4. 关联 tableView
    ui->tableView->setModel(model);

    // 设置表格列显示
    setupTableViewColumns();
}

user_repair::~user_repair()
{
    delete ui;
    if (model) {
        delete model;
    }
}

void user_repair::setupTableViewColumns()
{
    // 显示所有需要的列
    QStringList columnsToShow = {
        "repairid", "fault_type", "repair_statu",
        "quality", "service", "efficiency", "advice"
    };

    // 先隐藏所有列
    for(int i = 0; i < model->columnCount(); ++i) {
        ui->tableView->hideColumn(i);
    }

    // 显示需要的列并设置宽度
    for(const QString &column : columnsToShow) {
        int col = model->fieldIndex(column);
        if(col != -1) {
            ui->tableView->showColumn(col);

            // 设置不同列的宽度
            if(column == "repairid") {
                ui->tableView->setColumnWidth(col, 80);
            } else if(column == "fault_type" || column == "repair_statu") {
                ui->tableView->setColumnWidth(col, 100);
            } else if(column == "advice") {
                ui->tableView->setColumnWidth(col, 150);
            } else {
                ui->tableView->setColumnWidth(col, 80);
            }
        }
    }

    // 自动调整行高
    ui->tableView->resizeRowsToContents();

    // 设置表格属性
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
}

void user_repair::on_repaircheck_clicked()
{
    // 1. 获取业主名输入
    QString username = ui->username->text().trimmed();
    if (username.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入业主名");
        return;
    }

    // 2. 查询用户 ID
    Sqlmng* sqlManager = Sqlmng::instance();
    QSqlDatabase db = sqlManager->database();
    QSqlQuery query(db);
    query.prepare("SELECT userid FROM users WHERE username = :username");
    query.bindValue(":username", username);

    if (!query.exec()) {
        QMessageBox::critical(this, "错误", "查询用户失败：" + query.lastError().text());
        return;
    }
    if (!query.next()) {
        QMessageBox::warning(this, "提示", "未找到该业主");
        return;
    }
    QString currentUserid = query.value(0).toString();

    // 3. 设置过滤条件并查询
    model->setFilter(QString("userid = %1").arg(currentUserid));
    if (!model->select()) {
        QMessageBox::critical(this, "错误", "查询维修记录失败：" + model->lastError().text());
        return;
    }

    // 4. 设置表格列显示
    setupTableViewColumns();

    // 5. 检查数据
    if (model->rowCount() == 0) {
        QMessageBox::information(this, "提示", "该用户没有维修记录");
    }
}

void user_repair::on_tell_clicked()
{
    repair_a dialog(this);
    dialog.exec();
}

void user_repair::on_evaluate_clicked()
{
    repair_v dialog(this);
    dialog.exec();

    // 评价完成后刷新表格
    if (model) {
        model->select();
        setupTableViewColumns();
    }
}
