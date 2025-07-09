#ifndef WUYEMANAGERWINDOW_H
#define WUYEMANAGERWINDOW_H

#include <QDialog>
#include <QStandardItemModel>
namespace Ui {
class wuyemanagerwindow;
}

class wuyemanagerwindow : public QDialog
{
    Q_OBJECT

public:
    explicit wuyemanagerwindow(QWidget *parent = nullptr);
    ~wuyemanagerwindow();

private:
    Ui::wuyemanagerwindow *ui;
    QStandardItemModel m_model;
};

#endif // WUYEMANAGERWINDOW_H
