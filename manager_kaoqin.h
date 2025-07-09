#ifndef MANAGER_KAOQIN_H
#define MANAGER_KAOQIN_H

#include <QWidget>
#include <QStandardItemModel>
namespace Ui {
class manager_kaoqin;
}

class manager_kaoqin : public QWidget
{
    Q_OBJECT

public:
    explicit manager_kaoqin(QWidget *parent = nullptr);
    ~manager_kaoqin();

private:
    Ui::manager_kaoqin *ui;
    QStandardItemModel m_model;
};

#endif // MANAGER_KAOQIN_H
