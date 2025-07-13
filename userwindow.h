#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QMainWindow>
#include <QStatusBar>

#include "user_car.h"//车位 类的头文件
#include "user_payment.h"
#include "user_repair.h"
namespace Ui {
class userWindow;
}

class userWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit userWindow(QWidget *parent = nullptr);
    ~userWindow();
    user_car *ppage1=nullptr;//用来保存车位的实例化对象地址
    user_payment *ppage2=nullptr;
    user_repair *ppage3=nullptr;
    void initPage();
    void dealMenu();

private:
    Ui::userWindow *ui;
};

#endif // USERWINDOW_H
