#ifndef ATTEND_INFO_H
#define ATTEND_INFO_H

#include <QWidget>
#include <QSqlTableModel>

namespace Ui {
class Attend_info;
}

class Attend_info : public QWidget
{
    Q_OBJECT

public:
    explicit Attend_info(QWidget *parent = nullptr);
    ~Attend_info();

private:
    // 添加用户名查询方法
    QString getUsernameByUserid(int userid) const;

private slots:
    void on_bt_attend_clicked();    // 上班打卡
    void on_bt_oattend_clicked();    // 下班打卡
    void on_bt_refresh_clicked();    // 刷新按钮

private:
    Ui::Attend_info *ui;
    QSqlTableModel *model;  // 用于管理表格数据的模型

    // 辅助函数
    void refreshTable();             // 刷新表格数据
    void hideUnwantedColumns();      // 隐藏不需要的列
};

#endif // ATTEND_INFO_H
