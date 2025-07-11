#ifndef MANAGER_KAOQIN_H
#define MANAGER_KAOQIN_H
//#pragma execution_character_set("utf-8")
#include <QWidget>
#include <QStandardItemModel>
#include <QSqlRecord>
#include <QtSql>
#include <QDialog>
#include <QDataWidgetMapper>
#include <QFileDialog>
#include <QMessageBox>
#include <add_attend.h>
#include "sqlmng.h"
//#include "edit_attend.h"
namespace Ui {
class manager_kaoqin;
}

class manager_kaoqin : public QWidget
{
    Q_OBJECT

public:
    explicit manager_kaoqin(QWidget *parent = nullptr);
    ~manager_kaoqin();
    Sqlmng* m_sqlmng;
    QSqlDatabase SQLiteDBObject;//数据库
    QSqlQueryModel *P_SQLQueryModel;//数据库模型
    QItemSelectionModel *P_ItemSelectionModel;//选择模型
    void OpenSQLiteTableFunc();//打开数据库
    void connectDatabase();
    void updateTableData();
private slots:
    void on_btn_add_clicked();
    void on_btn_delete_clicked(); // 新增删除按钮槽函数


private:
    static const QString DEFAULT_DB_PATH;  // 声明静态常量
    Ui::manager_kaoqin *ui;
    QStandardItemModel m_model;
    add_attend m_addattend;

};

#endif // MANAGER_KAOQIN_H
