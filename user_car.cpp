#include "user_car.h"
#include "ui_user_car.h"
#include "sqlmng.h"
#include <QSqlTableModel>
#include <QMessageBox>
#include <QSqlQuery>

user_car::user_car(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::user_car),
    model(nullptr)
{
    ui->setupUi(this);

    // 初始化数据库模型
    Sqlmng* sqlManager = Sqlmng::instance();
    QSqlDatabase db = sqlManager->database();

    if (!db.isOpen()) {
        QMessageBox::critical(this, "错误", "数据库连接失败");
        return;
    }

    model = new QSqlTableModel(this, db);
    model->setTable("parking"); // 设置关联的表名

    // 连接按钮信号
    connect(ui->pushButton_2, &QPushButton::clicked, this, &user_car::on_pushButton_2_clicked);
}

user_car::~user_car()
{
    delete model;
    delete ui;
}

void user_car::on_application_clicked()
{
    carparking_a dialog(this);
    dialog.exec();
}

void user_car::on_pushButton_2_clicked()
{
    if (!model) {
        QMessageBox::critical(this, "错误", "数据模型未初始化");
        return;
    }

    // 设置表头显示名称
    model->setHeaderData(model->fieldIndex("parkingid"), Qt::Horizontal, "车位号");
    model->setHeaderData(model->fieldIndex("type"), Qt::Horizontal, "充电桩");
    model->setHeaderData(model->fieldIndex("size"), Qt::Horizontal, "车位大小");
    model->setHeaderData(model->fieldIndex("carnumber"), Qt::Horizontal, "车牌号");
    model->setHeaderData(model->fieldIndex("status"), Qt::Horizontal, "使用状态");
model->setFilter(QString("userid=3"));//强制查询userid=3的用户信息，后期改
    // 先查询数据
    if (!model->select()) {
        QMessageBox::critical(this, "错误", "查询车位信息失败: " + model->lastError().text());
        return;
    }

    // 将模型关联到表格视图
    ui->tableView->setModel(model);

    // 处理type列的数据显示 (1->有, 0->无)
    for (int i = 0; i < model->rowCount(); ++i) {
        QModelIndex typeIndex = model->index(i, model->fieldIndex("type"));
        int typeValue = model->data(typeIndex).toInt();
        model->setData(typeIndex, typeValue == 1 ? "有" : "无", Qt::DisplayRole);

        QModelIndex statusIndex = model->index(i, model->fieldIndex("status"));
        int statusValue = model->data(statusIndex).toInt();
        model->setData(statusIndex, statusValue == 1 ? "使用中" : "空闲", Qt::DisplayRole);
    }

    // 提交模型更改
    if (!model->submitAll()) {
        QMessageBox::warning(this, "警告", "数据提交失败: " + model->lastError().text());
    }

    // 强制刷新视图
    ui->tableView->viewport()->update();

    // 设置列宽
    ui->tableView->setColumnWidth(model->fieldIndex("parkingid"), 80);
    ui->tableView->setColumnWidth(model->fieldIndex("type"), 80);
    ui->tableView->setColumnWidth(model->fieldIndex("size"), 80);
    ui->tableView->setColumnWidth(model->fieldIndex("carnumber"), 120);
    ui->tableView->setColumnWidth(model->fieldIndex("status"), 80);

    // 隐藏不需要的列
    ui->tableView->hideColumn(model->fieldIndex("userid"));
    ui->tableView->hideColumn(model->fieldIndex("apply_time"));
    ui->tableView->hideColumn(model->fieldIndex("hire_money"));
    if (model->rowCount() == 0) {
            QMessageBox::information(this, "提示", "该用户没有车位信息");
        }
    }
