#ifndef MANAGER_KAOQIN_H
#define MANAGER_KAOQIN_H

#include <QDialog>
#include <QStandardItemModel>
#include <QSqlRecord>

namespace Ui {
class manager_kaoqin;
}

class manager_kaoqin : public QDialog
{
    Q_OBJECT

public:
    explicit manager_kaoqin(QWidget *parent = nullptr);
    ~manager_kaoqin();
    void setupConnections();
private slots:
    void onSearch();      // 执行搜索
    void onResetSearch(); // 重置搜索
private:
    Ui::manager_kaoqin *ui;
    QStandardItemModel *kaoqinModel;

    void initUI();
    void loadKaoqinData();
    // 直接在模型中更新行
    void updateUserRow(int row, const QSqlRecord &record);
    void addUserRow(const QSqlRecord &record);
    QString currentFilter;
};

#endif // MANAGER_KAOQIN_H
