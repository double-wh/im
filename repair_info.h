
#ifndef REPAIR_INFO_H
#define REPAIR_INFO_H

#include <QWidget>
#include <QStandardItemModel>
#include "add_repair.h"
#include "sqlmng.h"

namespace Ui {
class Repair_info;
}

class Repair_info : public QWidget
{
    Q_OBJECT

public:
    explicit Repair_info(QWidget *parent = nullptr);
    ~Repair_info();

private slots:
    void on_bt_repair_clicked();
    void on_bt_search_clicked();
    void on_bt_reset_clicked();

protected:
    void showEvent(QShowEvent *event) override;

private:
    Ui::Repair_info *ui;
    QStandardItemModel m_model;
    Sqlmng* m_sqlmng;

    void initModel();
    void loadDataFromDB(const QString& filter = "");
    void refreshData();
    QString buildSearchFilter() const;
    QString getUsernameByUserid(int userid) const; // 新增方法
};

#endif // REPAIR_INFO_H
