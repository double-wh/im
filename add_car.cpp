#include "add_car.h"
#include "ui_add_car.h"
#include <QMessageBox>
#include <QButtonGroup>

Add_car::Add_car(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Add_car)
{
    ui->setupUi(this);
    setWindowTitle("添加车位信息");
    setFixedSize(400, 250);

    // 设置单选按钮组
    QButtonGroup *chargingGroup = new QButtonGroup(this);
    chargingGroup->addButton(ui->have_charge, 1);   // 有充电桩
    chargingGroup->addButton(ui->no_charge, 0);     // 无充电桩

    // 设置默认选择
    ui->no_charge->setChecked(true);

    // 设置出租金额范围
    ui->double_money->setMinimum(0.0);
    ui->double_money->setMaximum(10000.0);
    ui->double_money->setValue(0.0);

    // 连接按钮信号
    connect(ui->bt_accept, &QPushButton::clicked, this, &Add_car::on_bt_accept_clicked);
    connect(ui->bt_reject, &QPushButton::clicked, this, &Add_car::on_bt_reject_clicked);
}

Add_car::~Add_car()
{
    delete ui;
}

QString Add_car::getCarSize() const {
    return ui->le_size->text().trimmed();
}

bool Add_car::getChargingStatus() const {
    return ui->have_charge->isChecked();
}

double Add_car::getHireMoney() const {
    return ui->double_money->value();
}

void Add_car::on_bt_accept_clicked()
{
    QString carSize = getCarSize();

    if (carSize.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "车位大小不能为空");
        ui->le_size->setFocus();
        return;
    }

    // 验证通过，接受对话框
    accept();
}

void Add_car::on_bt_reject_clicked()
{
    reject();
}
