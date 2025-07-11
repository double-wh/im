#include "add_attend.h"
#include "ui_add_attend.h"
#include<QSqlQuery>
#include<QMessageBox>
#include <QSqlError>

add_attend::add_attend(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::add_attend)
{
    ui->setupUi(this);

}

add_attend::~add_attend()
{
    delete ui;
}

void add_attend::on_saveButton_clicked()
{

    // 获取各控件输入的值
    QString idStr = ui->le_id->text(); // 假设id是可输入的，若为自增长可不获取
    QString name = ui->le_name->text();
    QDateTime punchInTime = ui->le_starttime->dateTime();
    QDateTime offWorkTime = ui->le_endtime->dateTime();
    QDateTime leaveTime = ui->le_leavetime->dateTime();
    QDateTime cancelLeaveTime = ui->le_returntime->dateTime();
    QString leaveStatus = ui->le_leavestatus->text();
    QDateTime modifyTime = ui->le_retime->dateTime();

    Sqlmng* sqlManager = Sqlmng::instance();//数据库连接

    if (!sqlManager->database().isOpen()) {
        qDebug() << "Database initialization failed!";
        return;
    }
    QSqlQuery query;
    query.prepare("INSERT INTO attend (userid, 姓名, 打卡时间, 下班时间, 请假时间, 销假时间, 请假状态, 修改时间) "
                  "VALUES (:id, :name, :punchInTime, :offWorkTime, :leaveTime, :cancelLeaveTime, :leaveStatus, :modifyTime)");

    // 绑定参数
    query.bindValue(":id", idStr);
    query.bindValue(":name", name);
    query.bindValue(":punchInTime", punchInTime);
    query.bindValue(":offWorkTime", offWorkTime);
    query.bindValue(":leaveTime", leaveTime);
    query.bindValue(":cancelLeaveTime", cancelLeaveTime);
    query.bindValue(":leaveStatus", leaveStatus);
    query.bindValue(":modifyTime", modifyTime);
    // 绑定参数...

    if (query.exec()) {
        QMessageBox::information(this, "成功", "数据保存成功");
        emit dataSavedSuccessfully();
        this->close();

    } else {
        QMessageBox::critical(this, "错误", "保存失败: " + query.lastError().text());
    }
}

void add_attend::on_pushButton_2_clicked()
{
    this->hide();
}
