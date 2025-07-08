#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include <string>
#include <vector>



class TaskManager {
private:
    std::string username;
    std::vector<Task> task_list;

public:
    TaskManager(const std::string& username);

    bool addTask(const Task& task);
    bool deleteTask(const std::string& task_id);
    std::vector<Task> getTasksByDate(const std::string& date);
    void showAllTasks() const;
    void loadFromFile();
    void saveToFile() const;

    bool isUnique(const Task& task);
    std::string getDate(const std::string& time);
    std::string getTime(const std::string& time);
};

#endif 