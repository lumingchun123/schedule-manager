#include "user.h"
#include "crypto.h"
#include <fstream>
#include <iostream>
using namespace std;


string username;
string password_hash;


User::User(){}
User::User(const string& uname, const string& raw_password){
    this->username = uname;
    this->password_hash = myhash(raw_password);
}

string User::getUsername() const {return this->username;}
bool User::verifyPassword(const string& raw_input){//用的时候先用用户输入构造一个User实例，之后再对这个实例调用这个函数进行验证
    string input_hash = myhash(raw_input);
    User user_searched = loadFromFile(this->username);//从数据库里查找user的真实信息
    if (user_searched.password_hash == "@"){//创建新用户
        user_searched.password_hash = input_hash;
        user_searched.saveToFile();
        cout << "未找到该用户，已经为您创建新用户" << endl;
        return true;
    }
    return user_searched.password_hash == this->password_hash;
}
string User::hashPassword(const string& raw_password){return myhash(raw_password);}
User User::loadFromFile(const string& uname){
    User current_user;
    bool found_flag = 0;//我们要去做一个查找
    ifstream fin("users.txt");
    while (fin >> current_user.username >> current_user.password_hash){
        if (current_user.username == uname) {found_flag = true; break;}
    }
    if (found_flag == true){//如果查找到，直接返回查找到的这个user对象
        return current_user;
    }
    fin.close();
    if (found_flag == 0){
        current_user.username = uname;
        current_user.password_hash = "@";//没查找到的话就在密码部分做个标记，到verify那一步再把新密码加上
        current_user.saveToFile();//没查找到，就新建一个对象并保存
        return current_user;
    }
}
void User::saveToFile() const {
    ofstream myfile("users.txt");
    myfile << this->username << " " << this->password_hash << endl;
    myfile.close();
}




int main(){
    User myuser = User("lumingchun", "xl123459");
    cout << myuser.verifyPassword("xl123459");
    myuser.saveToFile();

    return 0;
}