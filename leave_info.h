#ifndef LEAVE_INFO_H
#define LEAVE_INFO_H

#include <QWidget>
#include <QStandardItemModel>
#include "ui_leave_info.h" // Qt Designer 生成的UI头文件
#include <QAbstractItemView>  // 用于禁止表格编辑的枚举

namespace Ui {
class Leave_info;
}

class Leave_info : public QWidget
{
    Q_OBJECT

public:
    explicit Leave_info(QWidget *parent = nullptr);
    ~Leave_info();

private slots:
    void on_pushButton_back_clicked();

    void on_pushButton_leave_clicked();

    void on_pushButton_look_clicked();

private:
    Ui::Leave_info *ui;
    QStandardItemModel *model;  // 本地模型（支持虚拟统计行）
    // 私有方法
    void initTableModel();      // 初始化表格 + 统计行
    void connectButtons();      // 按钮连接（规范代码）
};

#endif // LEAVE_INFO_H
