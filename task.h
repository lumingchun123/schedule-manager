#ifndef TASK_H
#define TASK_H
#include <string>
#include <vector>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <iostream>
#include "user.h"
enum class Priority {
    LOW=0,
    MEDIUM=1,
    HIGH=2
};
enum class Category {

    WORK=0,
    PERSONAL=1,
    STUDY=2,
    HEALTH=3,
    OTHER=4
};
std::string priorityToString(Priority p);
std::string categoryToString(Category c);
Priority stringToPriority(const std::string& str) ;
Category stringToCategory(const std::string& str) ;
class Task {
private:
    std::string id;
    std::string name;
    std::string start_time;      // 使用 ISO 格式：YYYY-MM-DD HH:MM
    std::string reminder_time;
    bool reminded=false; // 是否已提醒过
public:
    Priority priority = Priority::MEDIUM;
    Category category = Category::OTHER;
    Task(); // 默认构造，供语音识别等调用
    Task(std::string name, std::string start_time, std::string reminder_time);
    void setReminded() ;
    bool getReminded()const ;
    std::string getId() const;
    std::string getStartTime() const;
    std::string getName() const;
    std::string getReminderTime() const;
    void setName(const std::string& new_name);
    void setStartTime(const std::string& new_start_time);
    void setReminderTime(const std::string& new_reminder_time);
    void setPriority(Priority p);
    void setCategory(Category c);
    std::string toString() const;
    std::string serialize() const;
    static Task deserialize(const std::string& line);
};
#endif
