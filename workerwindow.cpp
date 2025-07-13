#include "workerwindow.h"
#include "ui_workerwindow.h"
#include <QPushButton>
#include <QDebug>

workerWindow::workerWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::workerWindow),
    m_user(nullptr),
    m_parking(nullptr),
    m_repair(nullptr),
    m_payment(nullptr)
{
    ui->setupUi(this);
    initPage();
}

workerWindow::~workerWindow()
{
    delete ui;
}

void workerWindow::initPage()
{
    m_user = new User_Info(this);
    m_parking = new Parking_info(this);
    m_repair = new Repair_info(this);
    m_payment = new Payment_info(this);
    m_attend = new Attend_info(this);
    m_leave = new Leave_info(this);

    ui->stackedWidget->addWidget(m_user);
    ui->stackedWidget->addWidget(m_parking);
    ui->stackedWidget->addWidget(m_repair);
    ui->stackedWidget->addWidget(m_payment);
    ui->stackedWidget->addWidget(m_attend);
    ui->stackedWidget->addWidget(m_leave);

    ui->stackedWidget->setCurrentIndex(0);

    auto l = ui->tool->children();
    for(auto it:l){
        if(it->objectName().contains("wnm")){
            connect(static_cast<QPushButton*>(it),&QPushButton::clicked,this,&workerWindow::dealMenu);
        }
    }
}

void workerWindow::dealMenu()
{
    auto str = sender()->objectName();

    do
    {
        if("wnm_user" == str)
        {
            ui->stackedWidget->setCurrentIndex(0);
            break;
        }
        if("wnm_parking" == str)
        {
            ui->stackedWidget->setCurrentIndex(1);
            break;
        }
        if("wnm_repair" == str)
        {
            ui->stackedWidget->setCurrentIndex(2);
            break;
        }
        if("wnm_payment" == str)
        {
            ui->stackedWidget->setCurrentIndex(3);
            break;
        }
        if("wnm_attend" == str)
        {
            ui->stackedWidget->setCurrentIndex(4);
            break;
        }
        if("wnm_leave" == str)
        {
            ui->stackedWidget->setCurrentIndex(5);
            break;
        }
    }while (false);
}
