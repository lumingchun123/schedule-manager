#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <iostream>
#include <vector>
#include "task.h"
std::string getCurrentTime();
std::string getDate();
std::string getTime();

class TaskManager{
private:
    std::string username;
    std::vector<Task> task_list;

public:
    TaskManager();
    TaskManager(const std::string& username);
    bool addTask(const Task& task);
    bool deleteTask(const std::string& task_id);
    void setReminded(int index);
    void setName(const std::string& id, const std::string& new_name);
    void setStartTime(const std::string& id, const std::string& new_start_time);
    void setReminderTime(const std::string& id, const std::string& new_reminder_time);
    void setPriority(const std::string& id, Priority p);
    void setCategory(const std::string& id, Category c);
    std::vector<Task> getTasksByDate(const std::string& date);
    Task getTask(const std::string& id);
    void showAllTasks() const;
    void loadFromFile();
    void saveToFile() const;
    std::vector<Task> get_task_list() const;
    bool isUnique(const Task& task);
   // bool voice2task(const std::string& voice_file);//根据传入的音频文件的内容，向队列里添加一个task对象
};
#endif 
