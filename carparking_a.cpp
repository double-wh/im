#include "carparking_a.h"
#include "ui_carparking_a.h"

carparking_a::carparking_a(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::carparking_a),
    currentSize("") // 初始化当前选择的尺寸
{
    ui->setupUi(this);
    connect(ui->confirm, &QPushButton::clicked, this, &carparking_a::onConfirmClicked);

    ui->comboBox->addItem("请选择车位大小", "");
    ui->comboBox->addItem("大", "大");
    ui->comboBox->addItem("中", "中");
    ui->comboBox->addItem("小", "小");

    // 连接ComboBox的信号到槽
    connect(ui->comboBox, QOverload<const QString &>::of(&QComboBox::currentTextChanged),
            this, &carparking_a::on_comboBox_currentIndexChanged);
}

carparking_a::~carparking_a()
{
    delete ui;
}

void carparking_a::onConfirmClicked()
{
    QString username = ui->ownername->text().trimmed();
    QString carNumber = ui->number->text().trimmed();
    QString type = ui->yes->isChecked() ? "有" : "无";

    // 2. 校验用户名和车牌号不为空
    if (username.isEmpty() || carNumber.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名和车牌号不能为空！");
        return;
    }

    // 3. 校验是否选择车位类型（yes/no）
    bool ch = ui->yes->isChecked() || ui->no->isChecked();
    if (!ch) {
        QMessageBox::warning(this, "提示", "未选择车位类型");
        return;
    }

    // 4. 校验是否选择车位大小
    if (currentSize.isEmpty()) {
        QMessageBox::warning(this, "提示", "请选择车位大小");
        return;
    }

    // 5. 校验车牌号是否已存在
    Sqlmng* sqlManager = Sqlmng::instance();
    if (sqlManager->isCarNumberExists(carNumber)) {
        QMessageBox::warning(this, "提示", "该车牌号已提交过申请，不能重复申请！");
        return;
    }

    // 6. 提交申请到数据库（假设CarParkingInfoAdd返回void）
    try {
        sqlManager->CarParkingInfoAdd(username, type, currentSize, carNumber);
        QMessageBox::information(this, "成功", "车位申请已提交!");
        accept(); // 关闭对话框
    } catch (...) {
        QMessageBox::warning(this, "错误", "提交申请失败!");
    }
}

void carparking_a::on_comboBox_currentIndexChanged(const QString &text)
{
    currentSize = text;
    qDebug() << "选择的车位大小: " << currentSize;
}
