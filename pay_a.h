#ifndef PAY_A_H
#define PAY_A_H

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
class pay_a;
}

class pay_a : public QDialog
{
    Q_OBJECT

public:
    explicit pay_a(QWidget *parent = nullptr);
    ~pay_a();

private:
    Ui::pay_a *ui;
private slots:
    void onConfirmClicked();

private:
    QLineEdit *item;
    QLineEdit *money;


    QPushButton *wx;
     QPushButton *zfb;
      QPushButton *zgyl;

};

#endif // PAY_A_H
