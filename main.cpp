#include "task.h"
#include "user.h"
#include "command.h"
#include "task_manager.h"
#include "reminder.h"
#include <string>
#include <iostream>

using namespace std;

int main(int argc, char* argv[]){
    if (argc < 4) {
        std::cerr
            << "用法:\n"
            << "  ./myschedule <username> <password> run\n"
            << "  ./myschedule <username> <password> <command> [args]\n";
        return 1;
    }
    string username = argv[1];
    string password = argv[2];
    string cmd = argv[3];
    //登录与验证
    User user(username, password);
    if (!user.verifyPassword(password)){
        cout << "Incorrect Password." << endl;
        return 1;
    }
    //根据用户名加载任务管理器
    TaskManager tm(username);
    tm.loadFromFile();
    
    if (cmd == "run"){
        Reminder myreminder = Reminder(tm);
        myreminder.start();
        CommandHandler::runShellMode(user, tm);
        myreminder.stop();
    }
    else{
        vector<string> args(argv+3, argv+argc);//根据后面的指令读取
        CommandHandler::executeCommand(user, tm, args);
    }
    


    return 0;
}
