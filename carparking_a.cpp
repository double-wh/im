#include "carparking_a.h"
#include "ui_carparking_a.h"


carparking_a::carparking_a(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::carparking_a),
    currentSize("") // 初始化当前选择的尺寸
{
    ui->setupUi(this);
    connect(ui->confirm, &QPushButton::clicked, this, &carparking_a::onConfirmClicked);
    sqlManager = Sqlmng::getInstance(); // 获取Sqlmng单例


    ui->comboBox->addItem("请选择车位大小", "");
    ui->comboBox->addItem("大", "大");
    ui->comboBox->addItem("中", "中");
    ui->comboBox->addItem("小", "小");

    // 连接ComboBox的信号到槽
    connect(ui->comboBox, &QComboBox::currentTextChanged, this, &carparking_a::on_comboBox_currentIndexChanged);
}

carparking_a::~carparking_a()
{
    delete ui;
}
void carparking_a::onConfirmClicked()
{
    QString username = ui->ownername->text().trimmed();
    QString carNumber = ui->number->text().trimmed();

    int type = ui->yes->isChecked() ?1 : 0;

    if (username.isEmpty() || carNumber.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名和车牌号不能为空！");
        return;
    }

    bool ch = ui->yes->isChecked() || ui->no->isChecked();
    if(!ch){
        QMessageBox::warning(this,"提示","未选择车位类型");
        return;
    }

    if (currentSize.isEmpty()) {
        QMessageBox::warning(this, "提示", "请选择车位大小");
        return;
    }

    if (sqlManager->isCarNumberExists(carNumber)) {
        QMessageBox::warning(this, "提示", "该车牌号已提交过申请，不能重复申请！");
        return;
    }

    // 提交申请到数据库
    sqlManager->CarParkingInfoAdd(username, type, currentSize, carNumber);

    QMessageBox::information(this, "成功", "车位申请已提交!");

    // 关闭对话框

}

void carparking_a::on_comboBox_currentIndexChanged(const QString &text)
{
    currentSize = text; // 保存当前选择的车位大小
    qDebug() << "选择的车位大小: " << currentSize;
}
