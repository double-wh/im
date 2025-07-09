#ifndef PAYMENT_INFO_H
#define PAYMENT_INFO_H

#include <QWidget>

namespace Ui {
class Payment_info;
}

class Payment_info : public QWidget
{
    Q_OBJECT

public:
    explicit Payment_info(QWidget *parent = nullptr);
    ~Payment_info();

private:
    Ui::Payment_info *ui;
};

#endif // PAYMENT_INFO_H
