#include "payment_info.h"
#include "ui_payment_info.h"
#include "sqlmng.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>
#include <QHeaderView>

// 初始化静态成员变量
Sqlmng* Payment_info::m_sqlmng = Sqlmng::instance();

Payment_info::Payment_info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Payment_info)
{
    ui->setupUi(this);

    // 初始化模型和视图
    initModel();
    ui->tableView->setModel(&m_model);

    // 设置表格为只读模式
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 初始化搜索条件下拉框 - 将"用户ID"改为"用户名"
    ui->cb_search->addItem("缴费ID");
    ui->cb_search->addItem("用户名");
    ui->cb_search->addItem("缴费类型");
    ui->cb_search->setCurrentIndex(0);

    // 设置输入框占位符
    ui->le_search->setPlaceholderText("输入搜索内容");

    // 连接按钮信号槽
    connect(ui->bt_search, &QPushButton::clicked, this, &Payment_info::on_bt_search_clicked);
    connect(ui->bt_reset, &QPushButton::clicked, this, &Payment_info::on_bt_reset_clicked);

    // 初始加载数据
    loadDataFromDB();
}

Payment_info::~Payment_info()
{
    delete ui;
}

void Payment_info::initModel()
{
    m_model.clear();
    // 设置表头：缴费ID, 用户名, 缴费类型, 缴费金额, 余额, 缴费时间
    m_model.setHorizontalHeaderLabels(
        QStringList{"缴费ID", "用户名", "缴费类型", "缴费金额", "余额", "缴费时间"}
    );
}

QString Payment_info::getUsernameByUserid(int userid) const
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

void Payment_info::loadDataFromDB(const QString& filter)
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
    QString sql = "SELECT paymentid, userid, state, money, balance, pay_time FROM payment";

    // 添加过滤条件
    if (!filter.isEmpty()) {
        sql += " WHERE " + filter;
    }

    if (!query.exec(sql)) {
        qWarning() << "查询失败:" << query.lastError().text();
        QMessageBox::critical(this, "查询错误", "无法获取缴费信息: " + query.lastError().text());
        return;
    }

    // 清空旧数据
    m_model.removeRows(0, m_model.rowCount());

    // 填充数据
    int rowCount = 0;
    while (query.next()) {
        QList<QStandardItem*> rowItems;

        // 缴费ID
        QStandardItem *idItem = new QStandardItem(query.value(0).toString());
        idItem->setTextAlignment(Qt::AlignCenter);
        rowItems.append(idItem);

        // 用户ID -> 改为显示用户名
        int userId = query.value(1).toInt();
        QString username = getUsernameByUserid(userId);
        QStandardItem *usernameItem = new QStandardItem(username);
        usernameItem->setTextAlignment(Qt::AlignCenter);
        rowItems.append(usernameItem);

        // 缴费类型
        QString state = query.value(2).toString();
        QString stateText = "";
        if (state == "0") stateText = "水费";
        else if (state == "1") stateText = "电费";
        else if (state == "2") stateText = "燃气费";
        else if (state == "3") stateText = "物业费";
        else stateText = "其他";

        QStandardItem *stateItem = new QStandardItem(stateText);
        stateItem->setTextAlignment(Qt::AlignCenter);
        rowItems.append(stateItem);

        // 缴费金额
        double money = query.value(3).toDouble();
        QStandardItem *moneyItem = new QStandardItem(QString("¥%1").arg(money, 0, 'f', 2));
        moneyItem->setTextAlignment(Qt::AlignCenter);
        rowItems.append(moneyItem);

        // 余额
        double balance = query.value(4).toDouble();
        QStandardItem *balanceItem = new QStandardItem(QString("¥%1").arg(balance, 0, 'f', 2));
        balanceItem->setTextAlignment(Qt::AlignCenter);
        rowItems.append(balanceItem);

        // 缴费时间
        QString payTime = query.value(5).toString();
        if (!payTime.isEmpty()) {
            QDateTime dt = QDateTime::fromString(payTime, "yyyy-MM-dd HH:mm:ss");
            payTime = dt.toString("yyyy/MM/dd HH:mm");
        }
        QStandardItem *timeItem = new QStandardItem(payTime);
        timeItem->setTextAlignment(Qt::AlignCenter);
        rowItems.append(timeItem);

        m_model.appendRow(rowItems);
        rowCount++;
    }

    // 添加统计行（只显示总记录数，放在右下角）
    if (rowCount > 0) {
        QList<QStandardItem*> footerItems;

        // 创建一个单元格用于显示统计信息
        QStandardItem *footerItem = new QStandardItem(QString("总计: %1 条缴费记录").arg(rowCount));
        footerItem->setData("footer", Qt::UserRole); // 标记为footer
        footerItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        footerItem->setEditable(false);
        footerItems.append(footerItem);

        // 为其他5列创建空单元格
        for (int i = 1; i < 6; i++) {
            QStandardItem *emptyItem = new QStandardItem("");
            emptyItem->setEditable(false);
            footerItems.append(emptyItem);
        }

        m_model.appendRow(footerItems);

        // 合并整行（6列）为一个单元格
        ui->tableView->setSpan(m_model.rowCount() - 1, 0, 1, 6);
    }
}

void Payment_info::on_bt_search_clicked()
{
    QString searchText = ui->le_search->text().trimmed();
    QString searchType = ui->cb_search->currentText();
    QString filter = "";

    if (!searchText.isEmpty()) {
        if (searchType == "缴费ID") {
            bool ok;
            int paymentId = searchText.toInt(&ok);
            if (ok) {
                filter = QString("paymentid = %1").arg(paymentId);
            } else {
                QMessageBox::warning(this, "输入错误", "缴费ID必须是数字");
                return;
            }
        }
        else if (searchType == "用户名") {
            // 用户名搜索 - 需要先查询用户ID
            QSqlDatabase db = m_sqlmng->database();
            if (!db.isOpen()) {
                QMessageBox::critical(this, "错误", "数据库连接失败");
                return;
            }

            QSqlQuery query(db);
            query.prepare("SELECT userid FROM users WHERE username LIKE :username");
            query.bindValue(":username", "%" + searchText + "%");

            if (!query.exec()) {
                QMessageBox::critical(this, "查询错误", "用户名查询失败: " + query.lastError().text());
                return;
            }

            QStringList userIds;
            while (query.next()) {
                userIds.append(query.value(0).toString());
            }

            if (userIds.isEmpty()) {
                filter = "0=1"; // 没有匹配结果
            } else {
                filter = QString("userid IN (%1)").arg(userIds.join(','));
            }
        }
        else if (searchType == "缴费类型") {
            // 将中文类型转换为数据库存储的数字
            QString stateValue = "4"; // 默认为其他
            if (searchText == "水费") stateValue = "0";
            else if (searchText == "电费") stateValue = "1";
            else if (searchText == "燃气费") stateValue = "2";
            else if (searchText == "物业费") stateValue ="3";
            filter = QString("state = '%1'").arg(stateValue);
        }
    }

    loadDataFromDB(filter);
}

void Payment_info::on_bt_reset_clicked()
{
    ui->le_search->clear();
    ui->cb_search->setCurrentIndex(0);
    loadDataFromDB();
}

void Payment_info::showEvent(QShowEvent *event)
{
    loadDataFromDB();
    QWidget::showEvent(event);
}
