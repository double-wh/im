#ifndef REPAIR_INFO_H
#define REPAIR_INFO_H

#include <QWidget>

namespace Ui {
class Repair_info;
}

class Repair_info : public QWidget
{
    Q_OBJECT

public:
    explicit Repair_info(QWidget *parent = nullptr);
    ~Repair_info();

private:
    Ui::Repair_info *ui;
};

#endif // REPAIR_INFO_H
