#ifndef MANAGER_PIJIA_H
#define MANAGER_PIJIA_H

#include <QWidget>
#include <QStandardItemModel>
namespace Ui {
class manager_pijia;
}

class manager_pijia : public QWidget
{
    Q_OBJECT

public:
    explicit manager_pijia(QWidget *parent = nullptr);
    ~manager_pijia();

private:
    Ui::manager_pijia *ui;
    QStandardItemModel m_model;
};

#endif // MANAGER_PIJIA_H
