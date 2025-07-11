#include "add_people.h"
#include "ui_add_people.h"
#include <QMessageBox>
#include <QCryptographicHash> // 若用加密，需包含
#include <QSqlQuery>
#include <QSqlError>



add_people::add_people(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::add_people)

    {
        ui->setupUi(this);
        setWindowTitle("添加用户");
    }


add_people::~add_people()
{
    delete ui;
}

void add_people::on_bt_accept_clicked()
{

}

void add_people::on_bt_reject_clicked()
{

}
