#include "userlogin.h"
#include <QApplication>
#include "sqlmng.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    userlogin u;
    u.setWindowTitle("智慧小区系统");
    u.show();

    return a.exec();
}



