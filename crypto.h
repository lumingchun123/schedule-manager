#ifndef CRYPTO_H
#define CRYPTO_H
#include <string>
#include <functional>
#include <string>
#include <iostream>

std::string myhash(const std::string& raw_password);//返回原始密码的SHA256加密后的string
std::string generateId(const std::string& s) ;
#endif
