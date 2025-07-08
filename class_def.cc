class User {
private:
    std::string username;
    std::string password_hash;

public:
    User(const std::string& uname, const std::string& raw_password);

    std::string getUsername() const;

    bool verifyPassword(const std::string& raw_input);
    std::string hashPassword(const std::string& raw_password);

    static User loadFromFile(const std::string& uname);
    void saveToFile() const;
};

enum class Priority { HIGH, MEDIUM, LOW };
enum class Category { STUDY, WORK, LIFE, OTHER };

class Task {
private:
    std::string id;
    std::string name;
    std::string start_time;      // 使用 ISO 格式：YYYY-MM-DD HH:MM
    Priority priority = Priority::MEDIUM;
    Category category = Category::OTHER;
    std::string reminder_time;

public:
    Task(); // 默认构造，供语音识别等调用
    Task(std::string name, std::string start_time, std::string reminder_time);

    std::string getId() const;
    std::string getStartTime() const;
    std::string getName() const;

    std::string toString() const;
    std::string serialize() const;
    static Task deserialize(const std::string& line);
};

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
};

class Reminder {
private:
    const TaskManager* task_manager;
    bool running;
    std::thread worker;

public:
    Reminder(const TaskManager* manager);
    ~Reminder();

    void start();
    void stop();

private:
    void run(); // 后台循环检查
};
class CommandHandler {
public:
    static void showHelp();
    static void runShellMode(User& user, TaskManager& tm);
    static void executeCommand(User& user, TaskManager& tm, const std::vector<std::string>& args);
};
"""
myschedule/
├── main.cpp                 # 程序入口，解析命令行参数
├── command_handler.cpp/h    # 命令处理逻辑（run/addtask/showtask等）
├── user.cpp/h               # 用户类，包含用户名、口令校验等 me
├── task.cpp/h               # 任务类，定义任务结构与逻辑
├── task_manager.cpp/h       # 任务管理（增删改查、文件IO、检查提醒） me
├── crypto.cpp/h             # 加密模块，处理口令HASH
├── reminder.cpp/h           # 多线程提醒模块
├── audio_input.cpp/h        # 语音识别录入（如使用 Vosk）
├── utils.cpp/h              # 时间处理、输入校验等工具函数
├── data/
│   ├── users.txt            # 保存用户口令HASH
│   └── user1_tasks.txt      # 每个用户的任务文件
├── README.md

"""
