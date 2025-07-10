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
private slots:
    void onConfirmClicked();

private:
    QLineEdit *ownername;
    QLineEdit *size;
    QLineEdit *number;
    QLabel *label_3;
    QRadioButton *yes;
    QRadioButton *no;
    QPushButton *confirm;

};

    // 声明槽函数，用于处理 QComboBox 的信号，比如选项改变时触发

#endif // CARPARKING_A_H
