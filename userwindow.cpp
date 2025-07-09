#include "userwindow.h"
#include "ui_userwindow.h"
#include "user_car.h"
#include "user_payment.h"
#include "user_repair.h"
#include<QPushButton>

userWindow::userWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::userWindow)
{
    ui->setupUi(this);

//    connect(this->ppage1, &user_car::back, [=](){
//           this->ppage1->hide();
//           this->show();
//       });
//    connect(this->ppage2, &user_payment::back, [=](){
//           this->ppage2->hide();
//           this->show();
//       });
//    connect(this->ppage3, &user_repair::back, [=](){
//           this->ppage3->hide();
//           this->show();
//       });
    initPage();
   }

   userWindow::~userWindow()
   {
       delete ui;

   }

   void userWindow::initPage()
   {
       ppage1= new user_car(this);
       ppage2 = new user_payment(this);
       ppage3 = new user_repair(this);

      ui->stackedWidget->addWidget(ppage1);
      ui->stackedWidget->addWidget(ppage2);
      ui->stackedWidget->addWidget(ppage3);
      ui->stackedWidget->setCurrentIndex(0);
      auto l = ui->tool->children();
      for(auto it:l)
      {
          if(it->objectName().contains("a"))

          {
              connect(static_cast<QPushButton*>(it),&QPushButton::clicked,this,&userWindow::dealMenu);
          }
      }


   }
void userWindow::dealMenu()
{
    auto str=sender()->objectName();
do
    {
        if("car"==str){
            ui->stackedWidget->setCurrentIndex(0);
            break;
        }
        if("payment"==str){
            ui->stackedWidget->setCurrentIndex(1);
            break;
        }
        if("repair"==str){
            ui->stackedWidget->setCurrentIndex(2);
            break;
        }
    }while(false);
}




