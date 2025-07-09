#ifndef COMMAND_H
#define COMMAND_H
#include <string>
#include <vector>
#include <sstream>
#include "task.h"
#include "taskmanager.h"
#include "user.h"
class CommandHandler {
public:
    static void showHelp();
    static void runShellMode(User& user, TaskManager& tm);// 
    static void executeCommand(User& user, TaskManager& tm, std::vector<std::string>& args);
};
#endif
