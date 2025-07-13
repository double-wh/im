#include "user_payment.h"
#include "ui_user_payment.h"
#include <QPushButton>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDebug>
#include "sqlmng.h"
#include "userlogin.h"

user_payment::user_payment(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::user_payment),
    paymentModel(nullptr)
{
    ui->setupUi(this);
    this->setWindowTitle("用户缴费");

    // 初始化搜索选项
    initSearchOptions();

    // 获取数据库实例
    Sqlmng* sqlManager = Sqlmng::instance();

    // 检查数据库连接
    if (!sqlManager || !sqlManager->database().isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接失败");
        return;
    }

    // 初始化支付模型
    paymentModel = new QSqlTableModel(this, sqlManager->database());
    paymentModel->setTable("payment");
    paymentModel->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // 设置表头
    paymentModel->setHeaderData(paymentModel->fieldIndex("paymentid"), Qt::Horizontal, "缴费ID");
    paymentModel->setHeaderData(paymentModel->fieldIndex("userid"), Qt::Horizontal, "用户ID");
    paymentModel->setHeaderData(paymentModel->fieldIndex("state"), Qt::Horizontal, "缴费类型");
    paymentModel->setHeaderData(paymentModel->fieldIndex("money"), Qt::Horizontal, "金额");
    paymentModel->setHeaderData(paymentModel->fieldIndex("balance"), Qt::Horizontal, "余额");
    paymentModel->setHeaderData(paymentModel->fieldIndex("pay_time"), Qt::Horizontal, "缴费时间");

    ui->tableView->setModel(paymentModel);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    // 连接搜索按钮
    connect(ui->searchButton, &QPushButton::clicked, this, &user_payment::on_searchButton_clicked);

    // 获取当前登录用户ID
    int userId = getCurrentUserId();
    if (userId != -1) {
        // 使用用户ID进行操作
        qDebug() << "当前用户ID:" << userId;
    } else {
        qDebug() << "没有当前登录用户";
        return;
    }
    // 默认加载当前登录用户的所有缴费记录
    QString filter = QString("userid = %1").arg(userId);
    paymentModel->setFilter(filter);
    if (!paymentModel->select()) {
        QMessageBox::critical(this, "错误", "加载缴费记录失败:\n" + paymentModel->lastError().text());
    } else {
        ui->tableView->resizeColumnsToContents();
    }
}

void user_payment::initSearchOptions()
{
    // 设置默认选中"全部"
    ui->searchComboBox->setCurrentIndex(4); // "全部"是第5个选项(索引4)

    // 可以添加更多选项或从数据库动态加载
}

void user_payment::on_searchButton_clicked()
{
    // 获取当前登录用户ID
    int userId = getCurrentUserId();
    if (userId == -1) {
        qDebug() << "没有当前登录用户";
        return;
    }
    QString searchText = ui->searchComboBox->currentText();
    QString filter = QString("userid = %1").arg(userId);

    if (searchText != "全部") {
        // 安全处理：防止SQL注入
        QString safeSearchText = searchText;
        safeSearchText.replace("'", "''"); // 转义单引号

        // 精确匹配选择的缴费类型
        filter += QString(" AND state = '%1'").arg(safeSearchText);
    }

    qDebug() << "执行查询过滤条件:" << filter;

    // 设置过滤条件并执行查询
    paymentModel->setFilter(filter);

    if (!paymentModel->select()) {
        QMessageBox::critical(this, "查询失败",
                              QString("数据库错误: %1").arg(paymentModel->lastError().text()));
        qDebug() << "SQL查询错误:" << paymentModel->lastError().text();
        return;
    }

    // 调整列宽
    ui->tableView->resizeColumnsToContents();

    // 如果没有找到记录，显示提示信息
    if (paymentModel->rowCount() == 0 && searchText != "全部") {
        QMessageBox::information(this, "提示", QString("未找到%1的缴费记录").arg(searchText));
    }
}

user_payment::~user_payment()
{
    delete ui;
}

void user_payment::on_pay_clicked()
{
    pay_a dialog(this);
    dialog.exec();
}
