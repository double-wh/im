#ifndef USER_INFO_H
#define USER_INFO_H

#include <QWidget>
#include <sqlmng.h>

namespace Ui {
class User_Info;
}

class User_Info : public QWidget
{
    Q_OBJECT

public:
    explicit User_Info(QWidget *parent = nullptr);
    ~User_Info();

private:
    Ui::User_Info *ui;
    Sqlmng* sqlManager;
};

#endif // USER_INFO_H
