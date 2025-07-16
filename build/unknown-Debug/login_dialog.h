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
        resize(600, 150);
    }

    std::string getUsername() const { return loggedUser; }

private slots:
    void tryLogin()
    {
        const std::string u = editUser->text().trimmed().toStdString();
        const std::string p = editPwd ->text().toStdString();

        if(u.find(' ') != std::string::npos || p.find(' ') != std::string::npos || u.empty() || p.empty()) { //错误输入检测
            QMessageBox::warning(this, "警告", "用户名或密码格式错误");
            editUser ->clear();
            editPwd  ->clear();
        }
        else{
            User user = User(u, p);
            int flag = user.verifyPassword(p);
            if (flag == 0){
              //std::cout << "密码错误" << std::endl;
               QMessageBox::warning(this, "警告", "密码错误");
               editUser ->clear();
               editPwd  ->clear();
           }

           else if (flag == 2) {
               QMessageBox::information(this, "成功", "未找到该用户，已为您创建新用户");
               accept();
               loggedUser = u;
           }
           else {
              QMessageBox::information(this, "成功", "登录成功");
               accept();
               loggedUser = u;
           }}


    }

private:
    QLineEdit *editUser;
    QLineEdit *editPwd;
    std::string loggedUser;
};
