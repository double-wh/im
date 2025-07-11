#ifndef ADD_ATTEND_H
#define ADD_ATTEND_H

#include <QDialog>
#include <QSqlDatabase>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include "sqlmng.h"

namespace Ui {
class add_attend;
}

class add_attend : public QDialog
{
    Q_OBJECT

signals:  // 信号声明区域
    void dataSavedSuccessfully();
public:
    explicit add_attend(QWidget *parent = nullptr);
    ~add_attend();

    void loadAttendanceTableData();
private slots:
    void on_saveButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::add_attend *ui;
};

#endif // ADD_ATTEND_H
