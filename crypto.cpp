#include "crypto.h"
#include <functional>
#include <string>
#include <iostream>
using namespace std;

string myhash(const string& s){
    return to_string(hash<string>{}(s));//这里{}表示构造了一个临时函数，这个函数进行hash映射
}

int main(){
    string test = "test1";
    string hash_v = myhash(test); 
    cout << hash_v << endl;
}