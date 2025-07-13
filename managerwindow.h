#ifndef MANAGERWINDOW_H
#define MANAGERWINDOW_H

#include <QDialog>
#include <QMainWindow>
#include <QStatusBar>

#include "wuyemanagerwindow.h"
#include "manager_pijia.h"
#include "manager_kaoqin.h"
#include "manager_canshu.h"
#include "manager_chushi.h"



namespace Ui {
class managerwindow;
}

class managerwindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit managerwindow(QWidget *parent = nullptr);
    ~managerwindow();
    void initPage();
    void dealMenu();
signals:
    void back();


private:
    Ui::managerwindow *ui;
    wuyemanagerwindow *m_wuyepage;
    manager_pijia *m_pijiapage;
    manager_kaoqin *m_kaoqinpage;
    manager_canshu *m_canshupage;
    manager_chushi *m_chushipage;

};

#endif // RENSHIMANAGERWINDOW_H
