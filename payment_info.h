
#ifndef PAYMENT_INFO_H
#define PAYMENT_INFO_H

#include <QWidget>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include "sqlmng.h"

namespace Ui {
class Payment_info;
}

class Payment_info : public QWidget
{
    Q_OBJECT

public:
    explicit Payment_info(QWidget *parent = nullptr);
    ~Payment_info();

private slots:
    void on_bt_search_clicked();
    void on_bt_reset_clicked();

private:
    Ui::Payment_info *ui;
    QStandardItemModel m_model;       // 表格数据模型
    static Sqlmng* m_sqlmng;          // 数据库管理实例（单例）

    // 初始化模型
    void initModel();

    // 从数据库加载数据
    void loadDataFromDB(const QString& filter = "");

    // 重写显示事件
    void showEvent(QShowEvent *event) override;

    // 新增：根据userid获取username
    QString getUsernameByUserid(int userid) const;
};

#endif // PAYMENT_INFO_H
















