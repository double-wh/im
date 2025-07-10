#include "managerwindow.h"
#include "ui_managerwindow.h"
#include<QPushButton>
#include "wuyemanagerwindow.h"
#include "manager_pijia.h"
#include "manager_kaoqin.h"
#include "manager_canshu.h"
#include "manager_chushi.h"
#include <QMainWindow>
#include <QToolBox>
managerwindow::managerwindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::managerwindow)
  ,m_wuyepage(nullptr)
  ,m_pijiapage(nullptr)
  ,m_kaoqinpage(nullptr)
  ,m_canshupage(nullptr)
  ,m_chushipage(nullptr)

{
    ui->setupUi(this);
    QToolBox *toolBox = ui->toolBox;

        // 设置第一个页签的标题（索引从0开始）
        toolBox->setItemText(0, "人事管理");

        // 设置第二个页签的标题
        toolBox->setItemText(1, "系统设置");


        initPage();

}

managerwindow::~managerwindow()
{
    delete ui;
}
void managerwindow::initPage()
{
    m_wuyepage=new wuyemanagerwindow(this);
    ui->stackedWidget->addWidget(m_wuyepage);
    m_pijiapage=new manager_pijia(this);
    ui->stackedWidget->addWidget(m_pijiapage);
    m_kaoqinpage=new manager_kaoqin(this);
    ui->stackedWidget->addWidget(m_kaoqinpage);
    ui->stackedWidget->setCurrentIndex(0);
    auto l=ui->tool->children();
    for(auto it:l)
    {
        if(it->objectName().contains("btn"))
        {
            connect(static_cast<QPushButton*>(it),&QPushButton::clicked,this,&managerwindow::dealMenu);
        }
    }
    m_canshupage=new manager_canshu(this);
    ui->stackedWidget->addWidget(m_canshupage);
    m_chushipage=new manager_chushi(this);
    ui->stackedWidget->addWidget(m_chushipage);
    ui->stackedWidget->setCurrentIndex(0);
    auto ll=ui->tool_2->children();
    for(auto it:ll)
    {
        if(it->objectName().contains("btn"))
        {
            connect(static_cast<QPushButton*>(it),&QPushButton::clicked,this,&managerwindow::dealMenu);
        }
    }
}
void managerwindow::dealMenu()
{
    auto str =sender()->objectName();
    do
    {
        if("btn" == str)
        {
            ui->stackedWidget->setCurrentIndex(0);
            break;
        }
        if("btn_2" == str)
        {
            ui->stackedWidget->setCurrentIndex(1);
            break;
        }
        if("btn_3" == str)
        {
            ui->stackedWidget->setCurrentIndex(2);
            break;
        }
        if("btn_4" == str)
        {
            ui->stackedWidget->setCurrentIndex(3);
            break;
        }
        if("btn_5" == str)
        {
            ui->stackedWidget->setCurrentIndex(4);
            break;
        }
    }while(false);

}



