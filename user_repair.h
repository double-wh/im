#ifndef USER_REPAIR_H
#define USER_REPAIR_H

#include <QMainWindow>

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

private:
    Ui::user_repair *ui;
};

#endif // USER_REPAIR_H
