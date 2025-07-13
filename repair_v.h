#ifndef REPAIR_V_H
#define REPAIR_V_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QRadioButton>
#include <QWidget>
#include <QDebug>
#include "sqlmng.h"  // 包含数据库单例管理类

namespace Ui {
class repair_v;
}

class repair_v : public QDialog
{
    Q_OBJECT

public:
    explicit repair_v(QWidget *parent = nullptr);
    ~repair_v();

private slots:
    void onConfirmClicked();

private:
    // 获取评价结果
    QString getQualityRating() const;
    QString getServiceRating() const;
    QString getEfficiencyRating() const;

    // 验证输入
    bool validateInput();

    // 数据库操作
    bool saveEvaluationToDatabase();

    Ui::repair_v *ui;
};

#endif // REPAIR_V_H
