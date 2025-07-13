
#ifndef PARKING_INFO_H
#define PARKING_INFO_H

#include <QWidget>
#include <QStandardItemModel>
#include "sqlmng.h"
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
    void refreshData();
    void on_bt_addcar_clicked();
    void on_bt_cancelcar_clicked();
    void on_bt_search_clicked();
    void on_bt_reset_clicked();
    void on_bt_rent_clicked();

protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::Parking_info *ui;
    QStandardItemModel m_model;
    Sqlmng* m_sqlmng;

    void initModel();
    void loadDataFromDB(const QString& filter = "");
    QString buildSearchFilter() const;
    QString getUsernameByUserid(int userid) const; // 新增方法
};

#endif // PARKING_INFO_H
