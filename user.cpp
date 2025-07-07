#include "user.h"
#include "crypto.h"
using namespace std;

class User{
private:
    string username;
    string password_hash;

public:
    User(){}
    User(const string& uname, const string& raw_password){
        this->username = uname;
        this->password_hash = myhash(raw_password);
    }

    string getUsername() const {return this->username;}
    bool verifyPassword(const string& raw_input){//用的时候先用用户输入构造一个User实例，之后再对这个实例调用这个函数进行验证
        string input_hash = myhash(raw_input);
        User user_searched = loadFromFile(this->username);//从数据库里查找user的真实信息
        return user_searched.password_hash == this->password_hash;
    }
    string hashPassword(const string& raw_password){return myhash(raw_password);}
    static User loadFromFile(const string& uname){
        User current_user;
        current_user.username = uname;
        current_user.password_hash = myhash("");//todo 实现从文件中根据用户名读取数据。记得加条件检查。如果没找到的话就用current user创建一个对象。名称和密码都用this的。
        return current_user;
    }
    void save_to_file() const {}


};