#ifndef ADD_CAR_H
#define ADD_CAR_H

#include <QDialog>

namespace Ui {
class Add_car;
}

class Add_car : public QDialog
{
    Q_OBJECT

public:
    explicit Add_car(QWidget *parent = nullptr);
    ~Add_car();

private:
    Ui::Add_car *ui;
};

#endif // ADD_CAR_H
