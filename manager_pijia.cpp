#include "manager_pijia.h"
#include "ui_manager_pijia.h"

manager_pijia::manager_pijia(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::manager_pijia)
{
    ui->setupUi(this);
    ui->tableView->setModel(&m_model);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_model.setHorizontalHeaderLabels(QStringList{"id","姓名","岗位","联系电话","请假原因","请假时间","销假时间","当前状态"});
    //可以加数据
}

manager_pijia::~manager_pijia()
{
    delete ui;
}
