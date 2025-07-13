#ifndef CARPARKING_A_H
#define CARPARKING_A_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include<QRadioButton>
#include <QWidget>
#include<QDebug>
#include "sqlmng.h"
#include <QProgressDialog>
#include <QTimer>

namespace Ui {
class carparking_a;
}

class carparking_a : public QDialog
{
    Q_OBJECT

public:
    explicit carparking_a(QWidget *parent = nullptr);
    ~carparking_a();

private:
    Ui::carparking_a *ui;
    QString currentSize;
        Sqlmng* sqlManager;
private slots:
    void onConfirmClicked();

    void on_comboBox_currentIndexChanged(const QString &arg1);

//private:
//    QLineEdit *ownername;
//    QLineEdit *size;
//    QLineEdit *number;
//    QLabel *label_3;
//    QRadioButton *yes;
//    QRadioButton *no;
//    QPushButton *confirm;
//    QString currentSize;
//    Sqlmng* sqlManager;

};

    // 声明槽函数，用于处理 QComboBox 的信号，比如选项改变时触发

#endif // CARPARKING_A_H
