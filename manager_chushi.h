#ifndef MANAGER_CHUSHI_H
#define MANAGER_CHUSHI_H

#include <QWidget>

namespace Ui {
class manager_chushi;
}

class manager_chushi : public QWidget
{
    Q_OBJECT

public:
    explicit manager_chushi(QWidget *parent = nullptr);
    ~manager_chushi();

private:
    Ui::manager_chushi *ui;
};

#endif // MANAGER_CHUSHI_H
