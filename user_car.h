#ifndef USER_CAR_H
#define USER_CAR_H

#include <QMainWindow>
#include<QStandardItemModel>
#include <carparking_a.h>
#include <QSqlTableModel>
namespace Ui {
class user_car;
}

class user_car : public QMainWindow
{
    Q_OBJECT
private:
    Ui::user_car *ui;
    QSqlTableModel *model; // 用于显示车位信息的模型
public:
    explicit user_car(QWidget *parent = nullptr);
    ~user_car();
signals:
    void back();

private slots:
    void on_application_clicked();

    void on_pushButton_2_clicked();



};

#endif // USER_CAR_H
