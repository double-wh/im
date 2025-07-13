#include "repair_v.h"
#include "ui_repair_v.h"

repair_v::repair_v(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::repair_v)
{
    ui->setupUi(this);
    connect(ui->application, &QPushButton::clicked, this, &repair_v::onConfirmClicked);

    // 设置窗口标题
    this->setWindowTitle("维修评价");

    // 设置维修单号输入框的占位文本
    ui->lineEdit->setPlaceholderText("请输入维修单号");
}

repair_v::~repair_v()
{
    delete ui;
}

QString repair_v::getQualityRating() const
{
    if (ui->radioButton->isChecked()) return "优";
    if (ui->radioButton_2->isChecked()) return "良";
    if (ui->radioButton_3->isChecked()) return "差";
    return "";
}

QString repair_v::getServiceRating() const
{
    if (ui->radioButton_4->isChecked()) return "优";
    if (ui->radioButton_5->isChecked()) return "良";
    if (ui->radioButton_6->isChecked()) return "差";
    return "";
}

QString repair_v::getEfficiencyRating() const
{
    if (ui->radioButton_7->isChecked()) return "优";
    if (ui->radioButton_8->isChecked()) return "良";
    if (ui->radioButton_9->isChecked()) return "差";
    return "";
}

bool repair_v::validateInput()
{
    // 检查维修单号是否为空
    QString repairId = ui->lineEdit->text().trimmed();
    if (repairId.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入维修单号！");
        return false;
    }

    // 验证维修单号是否为数字
    bool ok;
    repairId.toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "提示", "维修单号必须是数字！");
        return false;
    }

    // 检查是否所有评价都已选择
    if (getQualityRating().isEmpty() ||
        getServiceRating().isEmpty() ||
        getEfficiencyRating().isEmpty()) {
        QMessageBox::warning(this, "提示", "请完整评价！");
        return false;
    }

    return true;
}

bool repair_v::saveEvaluationToDatabase()
{
    QString repairId = ui->lineEdit->text().trimmed();
    QString quality = getQualityRating();
    QString service = getServiceRating();
    QString efficiency = getEfficiencyRating();
    QString advice = ui->advice->text().trimmed();

    // 使用Sqlmng单例获取数据库连接
    Sqlmng* sqlManager = Sqlmng::instance();
    QSqlDatabase db = sqlManager->database();

    // 检查数据库连接
    if (!db.isOpen()) {
        QMessageBox::critical(this, "数据库错误", "数据库连接未打开");
        return false;
    }

    // 开始事务
    db.transaction();

    try {
        // 准备SQL语句
        QSqlQuery query(db);
        query.prepare("UPDATE repair SET "
                      "quality = :quality, "
                      "service = :service, "
                      "efficiency = :efficiency, "
                      "advice = :advice "
                      "WHERE repairid = :repairid");

        query.bindValue(":quality", quality);
        query.bindValue(":service", service);
        query.bindValue(":efficiency", efficiency);
        query.bindValue(":advice", advice);
        query.bindValue(":repairid", repairId.toInt());

        // 执行更新
        if (!query.exec()) {
            throw std::runtime_error(query.lastError().text().toStdString());
        }

        // 检查是否更新了记录
        if (query.numRowsAffected() <= 0) {
            throw std::runtime_error("未找到对应的维修单号");
        }

        // 提交事务
        db.commit();
        return true;

    } catch (const std::exception &e) {
        db.rollback();
        QMessageBox::critical(this, "数据库错误", QString("更新评价信息失败: %1").arg(e.what()));
        qDebug() << "数据库错误:" << e.what();
        return false;
    }
}

void repair_v::onConfirmClicked()
{
    // 验证输入
    if (!validateInput()) {
        return;
    }

    // 保存到数据库
    if (saveEvaluationToDatabase()) {
        QMessageBox::information(this, "成功", "评价已提交!");
        accept();  // 关闭对话框
    }
}
