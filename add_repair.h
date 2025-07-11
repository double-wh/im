#ifndef ADD_REPAIR_H
#define ADD_REPAIR_H

#include <QDialog>

namespace Ui {
class Add_repair;
}

class Add_repair : public QDialog
{
    Q_OBJECT

public:
    explicit Add_repair(QWidget *parent = nullptr);
    ~Add_repair();

private:
    Ui::Add_repair *ui;
};

#endif // ADD_REPAIR_H
