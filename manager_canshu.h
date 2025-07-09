#ifndef MANAGER_CANSHU_H
#define MANAGER_CANSHU_H

#include <QWidget>

namespace Ui {
class manager_canshu;
}

class manager_canshu : public QWidget
{
    Q_OBJECT

public:
    explicit manager_canshu(QWidget *parent = nullptr);
    ~manager_canshu();

private:
    Ui::manager_canshu *ui;
};

#endif // MANAGER_CANSHU_H
