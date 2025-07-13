#ifndef MANAGER_PIJIA_H
#define MANAGER_PIJIA_H

#include <QWidget>
#include <QStandardItemModel>
#include "sqlmng.h"

namespace Ui {
class manager_pijia;
}

class manager_pijia : public QWidget
{
    Q_OBJECT

public:
    explicit manager_pijia(QWidget *parent = nullptr);
    ~manager_pijia();

private slots:
    void onApprove();
    void onReject();

private:
    void initUI();
    void setupConnections();
    void loadPijiaData();
    void updateLeaveStatus(const QString& leaveId, const QString &status);

    Ui::manager_pijia *ui;
    QStandardItemModel *pijiaModel;
};

#endif // MANAGER_PIJIA_H
