#include "wuyemanagerwindow.h"
#include "ui_wuyemanagerwindow.h"
#include <QStandardItemModel>
wuyemanagerwindow::wuyemanagerwindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::wuyemanagerwindow)
{
    ui->setupUi(this);
    ui->tableView->setModel(&m_model);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_model.setHorizontalHeaderLabels(QStringList{"id","姓名","岗位","联系电话"});

}

wuyemanagerwindow::~wuyemanagerwindow()
{
    delete ui;
}
