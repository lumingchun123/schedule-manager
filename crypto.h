#ifndef CRYPTO_H
#define CRYPTO_H
#include <string>


std::string myhash(const std::string& raw_password);//返回原始密码的SHA256加密后的string,返回值是size_t类型，和自带的hash函数保持一致

#endif
