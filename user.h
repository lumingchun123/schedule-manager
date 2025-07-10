#ifndef USER_H
#define USER_H
#include <string>
#include <fstream>
#include <iostream>
class User {
private:
    std::string username;
    std::string password_hash;
    
public:
    User();
    User(const std::string& uname, const std::string& raw_password);

    std::string getUsername() const;

    bool verifyPassword(const std::string& raw_input);
    std::string hashPassword(const std::string& raw_password);

    static User loadFromFile(const std::string& uname);
    void saveToFile() const;
};
#endif
