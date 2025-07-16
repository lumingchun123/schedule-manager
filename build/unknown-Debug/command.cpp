#include "command.h"
using namespace std;
void CommandHandler::showHelp() {
    cout << "Available commands:" << endl;
    cout << "1. add <task_name> <start_time> <reminder_time> [<priority>] [<category>]" << endl;
    cout << "   - Adds a new task with the specified name, start time, reminder time. Priority and category are optional. " << endl;
    cout << "   - Priority can be LOW, MEDIUM, or HIGH. Category can be WORK, PERSONAL, STUDY, HEALTH, or OTHER." << endl;
    cout << "   - Start time and reminder time should be in the format YYYY-MM-DD HH:MM." << endl;
    cout << "   - Example: add 'Task Name' '2025-07-09 10:00' '2025-07-10 09:00' HIGH WORK" << endl;
    cout << "2. delete <task_id>" << endl;
    cout << "   - Deletes the task with the specified ID." << endl;
    cout << "3. showall" << endl;   
    cout << "   - Displays all tasks." << endl;
    cout << "4. showdate <date>" << endl;
    cout << "   - Displays tasks for the specified date." << endl;
    cout << "5. help" << endl;
    cout << "   - Displays this help message." << endl;
    cout << "6. exit" << endl;
    cout << "   - Exits the shell mode and saves changes." << endl;
    cout << "7. voicemode <file_name>" << endl;
    cout << "   - Uses your voice to add a task."<<endl;
    return;
}
void CommandHandler::runShellMode(User& user, TaskManager& tm) {
    cout << "Welcome to the task management shell!" << endl;
    cout << "Type 'help' for a list of commands." << endl;
    string command;
    while (true) {
        cout << user.getUsername() << " >>> ";
        getline(cin,command); // 读取一行命令
        if (command.empty()) { // 如果输入为空，提示重新输入
            cout << "No command entered. Please try again." << endl;
            continue;
        }
        if (command == "exit") { // 退出命令行，自动保存。
            cout << "Exiting shell mode. Changes have been automatically saved." << endl;
            tm.saveToFile();
            return ; 
        }
        vector<string> tokens;
        stringstream ss(command); // 使用 stringstream 分割命令
        string tmp;
        while (ss >> tmp) {
            tokens.push_back(tmp);
        } //读取命令，分段保存并进入执行。
        executeCommand(user, tm, tokens);
    }
}
void CommandHandler::executeCommand(User& user, TaskManager& tm, vector<string>& token) {
    if (token.empty()) {
        cout << "No command entered." << endl;
        return;
    }
    string command = token[0];
    if (command == "help") {
        showHelp();
    } else if (command == "add") { //添加任务
        if (token.size() < 4) {
            cout << "Usage: add <task_name> <start_time> <reminder_time>" << endl;
            cout << "Priority and Category settings are optional." << endl;
            cout << "Example: add Task Name' '2023-10-01 10:00' '2023-10-01 09:00' HIGH WORK" << endl;
            return;
        }
        string input;
        string name = token[1]; // 任务名称
        string start_time_date = token[2]; // 任务开始时间
        string start_time_hm = token[3];
        string reminder_time_date = token[4];
        string reminder_time_hm = token[5]; // 任务提醒时间
        if(reminder_time_date.size() != 10 || reminder_time_date[4] != '-' || reminder_time_date[7] != '-' 
        || start_time_date.size() != 10 || start_time_date[4] != '-' || start_time_date[7] != '-'
        || start_time_hm.size() != 5 || start_time_hm[2] != ':' || reminder_time_hm.size() != 5 || reminder_time_hm[2] != ':') {
            cout << "Invalid time format. Use YYYY-MM-DD." << endl;
            return;
        }
        string start_time = start_time_date + " " + start_time_hm;
        string reminder_time = reminder_time_date + " " +reminder_time_hm;
       Task task(name, start_time, reminder_time); // 创建任务对象
        if ( !token[6].empty()){
            task.priority = stringToPriority(token[6]); // 设置任务优先级
        }
        if ( !token[7].empty()) {
            task.category = stringToCategory(token[7]); // 设置任务类别
        }
        if (!tm.isUnique(task)) {//处理相同任务冲突   
            cout << "Task with the same ID already exists." << endl;
            return;}
        if (tm.addTask(task)) {
            cout << "Task added successfully." << endl;
        } else {
            cout << "Failed to add task." << endl;
        }
    } else if (command == "delete") { //删除任务
        if (token.size() < 2) {
            cout << "Usage: delete <task_id>" << endl;
            return;
        }
        if (tm.deleteTask(token[1])) {
            cout << "Task deleted successfully." << endl;
        } else {
            cout << "Failed to delete task." << endl;
        }
    } else if (command == "showall") {
        tm.showAllTasks();
    } else if (command == "showdate") {//按照日期显示任务
        if (token.size() < 2) {
            cout << "Usage: showdate <date>(Y-MM-DD)" << endl;
            return;
        }
        string date = token[1];
        vector<Task> tasks = tm.getTasksByDate(date);
        if (tasks.empty()) {
            cout << "No tasks found for date: " << date << endl;
        } else {
            for (Task task : tasks) { //遍历tasks容器并输出对应的任务信息
                cout << task.toString() << endl;
            }
        }
    } /*else if (command == "voicemode"){
        string file_name = token[1];
        tm.voice2task(file_name);
        cout << file_name << " has been successfully added to your task list." << endl;
    }*/
    else {
        cout << "Unknown command: " << command << endl;
    }
}
