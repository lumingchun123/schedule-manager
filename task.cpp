#include"task.h"
#include"task_manager.h"
#include"crypto.h"
using namespace std;
string priorityToString(Priority p) { //将优先级转换为字符串
    switch (p) {
        case Priority::LOW: return "Low";
        case Priority::MEDIUM: return "Medium";
        case Priority::HIGH: return "High";
        default: return "Unknown";
    }
}
void Task::setReminded() { //设置提醒状态
    reminded = true;
    return;
}  
bool Task::getReminded() const { //获取提醒状态
    return reminded;
}
string categoryToString(Category c) { //将类别转换为字符串
    switch (c) {
        case Category::WORK: return "Work";
        case Category::PERSONAL: return "Personal";
        case Category::STUDY: return "Study";
        case Category::HEALTH: return "Health";
        case Category::OTHER: return "Other";
        default: return "Unknown";
    }
}
Priority stringToPriority(const string& str) { //将字符串转换为优先级枚举
    if (str == "Low" || str == "0") return Priority::LOW;
    if (str == "Medium" || str == "1") return Priority::MEDIUM;
    if (str == "High" || str == "2") return Priority::HIGH;
    return Priority::MEDIUM; // 默认返回中等优先级
}

Category stringToCategory(const string& str) { //将字符串转换为类别枚举
    if (str == "Work"  || str == "0") return Category::WORK;
    if (str == "Personal" || str == "1") return Category::PERSONAL;
    if (str == "Study" || str == "2") return Category::STUDY;
    if (str == "Health" || str == "3") return Category::HEALTH;
    if (str == "Other" || str == "4") return Category::OTHER;
    return Category::OTHER; // 默认返回其他类别
}

Task::Task() {
    // 默认构造函数
}
Task::Task(string name, string start_time, string reminder_time)
    : name(name), start_time(start_time), reminder_time(reminder_time) { //三参数构造函数
    priority = Priority::MEDIUM;
    category = Category::OTHER;// 使用默认优先级和类别
    id=generateId(name + start_time); // 生成唯一ID
}

string Task::getId() const {
    return id;
}
string Task::getStartTime() const {
    return start_time;
}
string Task::getName() const {
    return name;
}
string Task::getReminderTime() const {
    return reminder_time;
}
string Task::toString() const { //打印任务信息
    std::ostringstream ss;
    ss << "ID: "          << id << '\n'
       << "Name: "        << name << '\n'
       << "Start Time: "  << start_time << '\n'
       << "Priority: "    << priorityToString(priority) << '\n'
       << "Category: "    << categoryToString(category) << '\n'
       << "Reminder Time: " << reminder_time;
    return ss.str();
}
string Task::serialize() const { //将任务序列化为字符串
    string ss;
    ss = id + ","+ name + "," + start_time + ","  + reminder_time+ ","
            + to_string(static_cast<int>(priority)) + "," // 将 Priority 转换为整数
            + to_string(static_cast<int>(category)) ;// 将 Category 转换为整数
    return ss;
}
Task Task::deserialize(const string& line) { //从字符串读取任务
    stringstream ss(line); // 使用 stringstream 解析字符串
    Task task;
    vector<string> tokens;
    string token;
    while (getline(ss, token, ',')) { // 按逗号分割
        tokens.push_back(token);
    }
    if (tokens.size() < 5) { // 检查是否有足够的字段
        cerr << "Invalid task format." << endl;
        return task; // 返回一个空任务
    }
    task.id = tokens[0];
    task.name = tokens[1];
    task.start_time = tokens[2];
    task.reminder_time = tokens[3];
    task.priority = stringToPriority(tokens[4]); // 将字符串转换为枚举类型
    task.category = stringToCategory(tokens[5]); // 将字符串转换为枚举类型
    return task; // 返回解析后的任务对象
}

void Task::setName(const std::string& new_name){
    this->name = new_name;
}
void Task::setStartTime(const std::string& new_start_time){
    this->start_time = new_start_time;
}
void Task::setReminderTime(const std::string& new_reminder_time){
    this->reminder_time = new_reminder_time;
}
void Task::setPriority(Priority p){
    this->priority = p;
}
void Task::setCategory(Category c){
    this->category = c;
}
