#include "manager_kaoqin.h"
#include "ui_manager_kaoqin.h"

manager_kaoqin::manager_kaoqin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::manager_kaoqin)
{
    ui->setupUi(this);
    ui->tableView->setModel(&m_model);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_model.setHorizontalHeaderLabels(QStringList{"id","姓名","岗位","打卡时间","下班时间"});
}

manager_kaoqin::~manager_kaoqin()
{
    delete ui;
}
