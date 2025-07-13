#ifndef WORKERWINDOW_H
#define WORKERWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QStatusBar>

#include "user_info.h"
#include "repair_info.h"
#include "payment_info.h"
#include "parking_info.h"
#include "attend_info.h"
#include "leave_info.h"

namespace Ui {
class workerWindow;
}

class workerWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit workerWindow(QWidget *parent = nullptr);
    ~workerWindow();
    void initPage();
    void dealMenu();
    void setUserInfo(const QString);


private:
    Ui::workerWindow *ui;
    User_Info *m_user;
    Parking_info *m_parking;
    Repair_info *m_repair;
    Payment_info *m_payment;
    Attend_info *m_attend;
    Leave_info *m_leave;
};

#endif // WORKERWINDOW_H
