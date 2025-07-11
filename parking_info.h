#ifndef PARKING_INFO_H
#define PARKING_INFO_H

#include <QWidget>
#include "add_car.h"

namespace Ui {
class Parking_info;
}

class Parking_info : public QWidget
{
    Q_OBJECT

public:
    explicit Parking_info(QWidget *parent = nullptr);
    ~Parking_info();

private slots:
    void on_pushButton_add_clicked();

private:
    Ui::Parking_info *ui;
};

#endif // PARKING_INFO_H
