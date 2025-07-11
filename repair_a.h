#ifndef REPAIR_A_H
#define REPAIR_A_H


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
class repair_a;
}

class repair_a : public QDialog
{
    Q_OBJECT

public:
    explicit repair_a(QWidget *parent = nullptr);
    ~repair_a();

private:
    Ui::repair_a *ui;
private slots:
    void onConfirmClicked();

private:
    QLineEdit *ownerid;
    QLineEdit *type;
    QLineEdit *message;

    QPushButton *application;

};


#endif // REPAIR_A_H
