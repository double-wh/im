#ifndef REPAIR_INFO_H
#define REPAIR_INFO_H

#include <QWidget>
#include <add_repair.h>

namespace Ui {
class Repair_info;
}

class Repair_info : public QWidget
{
    Q_OBJECT

public:
    explicit Repair_info(QWidget *parent = nullptr);
    ~Repair_info();

private slots:
    void on_addbt_clicked();

private:
    Ui::Repair_info *ui;
};

#endif // REPAIR_INFO_H
