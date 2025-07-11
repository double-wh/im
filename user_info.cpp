#include "user_info.h"
#include "ui_user_info.h"

#include<add_people.h>
#include"sqlmng.h"
#include <QSqlQuery>
#include <QSqlError>
User_Info::User_Info(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::User_Info)
{
    ui->setupUi(this);
    connect(ui->bt_adduser, &QPushButton::clicked, this, &User_Info::on_bt_adduser_clicked);
//    initModel();
//    ui->tableView->setModel(&m_model);
//    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//    loadDataFromDB();
    //ui->tableView->setModel(&m_modal);
    //m_modal.setHorizontalHeaderLabels(QStringList{"用户ID","用户名","密码","权限","联系方式","备注","职位","最近一次登录","创建时间","修改时间","查询时间"});
}

User_Info::~User_Info()
{
    delete ui;
}

void User_Info::initPage(QString strCondition)
{
    //查询数据库并且显示
    //Sqlmng::getInstance()->getUsers(strCondition);
}

void User_Info::on_bt_canceluser_clicked()
{
    //删除用户
}

void User_Info::on_bt_adduser_clicked()
{
    //导入用户
    add_people *add=new add_people(this);
    add->setWindowTitle("添加");

    add->exec();

}
void User_Info::on_le_search_textChanged(const QString &arg1)
{

}






/*void User_Info::initModel()
{
    m_model.setHorizontalHeaderLabels(QStringList{"用户ID","用户名","密码","权限","联系方式","备注","职位","最近一次登录","创建时间","修改时间","查询时间"});
}
void User_Info::loadDataFromDB()
{
    m_model.clear();
    initModel();
//    QString dbPath = "D:/Qt/documents(3)/build-intelligentCommunity-Desktop_Qt_5_12_2_MinGW_64_bit-Debug/intelligentCommunity.db";
//    qDebug() << "数据库路径:" << dbPath;

//    if(!m_sqlMgr.openDB(dbPath)){
        qWarning() << "数据库打开失败：" << m_sqlMgr.lastError().text();
        return;
    }
    QSqlQuery query = m_sqlMgr.query("SELECT userid,username,password,role,tel,note,position,last_login,create_time,update_time,search_time FROM users");
    if (query.lastError().isValid()) {
        qWarning() << "数据库查询失败：" << query.lastError().text();
        qWarning() << "SQL:" << query.lastQuery(); // 打印完整SQL
        return;
    }
    while (query.next()) {

        QList<QStandardItem*> rowItems;

        for (int col = 0; col < m_model.columnCount(); ++col) {
            QVariant data = query.value(col);
            rowItems.append(new QStandardItem(data.toString()));

        }


        m_model.appendRow(rowItems);

    }
    qDebug() << "模型加载行数：" << m_model.rowCount();


}
// 在 User_Info 类中添加刷新函数
void User_Info::refreshData() {
    // 清空旧数据，确保不重复
    m_model.clear();
    initModel();
    loadDataFromDB();

    ui->tableView->reset();           // 重置视图
    ui->tableView->viewport()->update(); // 更新视口
}

// 在窗口激活时刷新（可选）
void User_Info::showEvent(QShowEvent *event) {
    refreshData();
    QWidget::showEvent(event);
}*/
