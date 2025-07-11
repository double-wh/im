#ifndef USER_REPAIR_H
#define USER_REPAIR_H

#include <QMainWindow>
#include<repair_a.h>
#include<repair_v.h>
namespace Ui {
class user_repair;
}

class user_repair : public QMainWindow
{
    Q_OBJECT

public:
    explicit user_repair(QWidget *parent = nullptr);
    ~user_repair();

signals:
    void back();

private slots:
    void on_tell_clicked();

    void on_evaluate_clicked();

private:
    Ui::user_repair *ui;
};

#endif // USER_REPAIR_H
