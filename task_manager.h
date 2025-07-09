#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include <string>
#include <vector>
#include "task.h"
std::string getCurrentTime();
std::string getDate();
std::string getTime();



class TaskManager {
private:
    std::string username;
    std::vector<Task> task_list;

public:
    TaskManager();
    TaskManager(const std::string& username);

    bool addTask(const Task& task);
    bool deleteTask(const std::string& task_id);
    std::vector<Task> getTasksByDate(const std::string& date);
    void showAllTasks() const;
    void loadFromFile();
    void saveToFile() const;
    std::vector<Task> get_task_list() const;
    bool isUnique(const Task& task);
    void voice2task(const std::string& voice_file);//根据传入的音频文件的内容，向队列里添加一个task对象
};

#endif 