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
    // 获取用户输入的方法
    QString getCarSize() const;
      bool getChargingStatus() const;
      double getHireMoney() const;
private slots:
      void on_bt_accept_clicked();

      void on_bt_reject_clicked();

private:
    Ui::Add_car *ui;
};

#endif // ADD_CAR_H
