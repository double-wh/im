#ifndef ADD_PEOPLE_H
#define ADD_PEOPLE_H

#include <QDialog>
#include <sqlmgr.h>
namespace Ui {
class add_people;
}

class add_people : public QDialog
{
    Q_OBJECT

public:
    explicit add_people(QWidget *parent = nullptr);
    ~add_people();

private slots:
    void on_bt_accept_clicked();

    void on_bt_reject_clicked();

private:
    Ui::add_people *ui;
SqlMgr* m_sqlMgr;
QString encryptPassword(const QString& password);
};

#endif // ADD_PEOPLE_H
