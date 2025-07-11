#ifndef REPAIR_V_H
#define REPAIR_V_H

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

    QLineEdit *advice;
    QLabel *label_2;
    QRadioButton *radioButton;
     QRadioButton *radioButton_2;
      QRadioButton *radioButton_3;
      QLabel *label_3;
       QRadioButton *radioButton_4;
        QRadioButton *radioButton_5;
         QRadioButton *radioButton_6;
         QLabel *label_4;
          QRadioButton *radioButton_7;
           QRadioButton *radioButton_8;
            QRadioButton *radioButton_9;
    QPushButton *application;


private:
    Ui::repair_v *ui;
};

#endif // REPAIR_V_H
