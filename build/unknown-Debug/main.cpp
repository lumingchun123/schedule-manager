#include "mainwindow.h"
#include <QApplication>
#include "login_dialog.h"
#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    LoginDialog login;


    if (login.exec() != QDialog::Accepted)  // 用户取消/关闭
        return 0;

    const std::string username = login.getUsername();
    MainWindow win(username);
    win.show();
    return app.exec();
}
