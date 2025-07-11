#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include "user.h"            // 你已有的 User 类

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr)
        : QDialog(parent)
    {
        setWindowTitle("登录 MySchedule");
        setModal(true);

        auto *form = new QFormLayout;
        editUser = new QLineEdit;   form->addRow("用户名", editUser);
        editPwd  = new QLineEdit;   editPwd->setEchoMode(QLineEdit::Password);
        form->addRow("口  令", editPwd);

        auto *btnLogin = new QPushButton("登录");
        connect(btnLogin, &QPushButton::clicked, this, &LoginDialog::tryLogin);

        auto *lay = new QVBoxLayout(this);
        lay->addLayout(form);
        lay->addWidget(btnLogin);
        resize(260, 120);
    }

    std::string getUsername() const { return loggedUser; }

private slots:
    void tryLogin()
    {
        const std::string u = editUser->text().trimmed().toStdString();
        const std::string p = editPwd ->text().toStdString();


        User user = User(u, p);
        if (!user.verifyPassword(p)){
            //std::cout << "密码错误" << std::endl;
            QMessageBox::warning(this, "警告", "密码错误");
            reject();

        }
        else {
            //std::cout << "密码正确" << std::endl;
            accept();
            loggedUser = u;
        }


    }

private:
    QLineEdit *editUser;
    QLineEdit *editPwd;
    std::string loggedUser;
};
