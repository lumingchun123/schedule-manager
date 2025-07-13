#include "task.h"
#include "task_manager.h"
#include "crypto.h"
using namespace std;

string getCurrentTime(){//返回我们要的标准化输出：YYYY-MM-DD HH:MM

    auto now = std::chrono::system_clock::now();

    // 转换为 time_t 类型
    std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);

    // 转换为 tm 结构体（本地时间）
    std::tm local_tm = *std::localtime(&now_time_t);

    // 用字符串流格式化输出
    std::ostringstream oss;
    oss << std::put_time(&local_tm, "%Y-%m-%d %H:%M");

    return oss.str();
}
string getDate(const string& time){//从start_time里把date和time分开来
    string date;
    string hm;//hm == hour&minute
    istringstream iss(time);//因为我们的时间是以空格的方式分开了日期和时间，这里我们转化为string输入流，方便读取；
    iss >> date >> hm;
    return date;

}

string getTime(const string& time){
    string date;
    string hm;
    istringstream iss(time);
    iss >> date >> hm;
    return hm;
}



//定义一个小函数来排序
vector<Task> rankByTime(vector<Task> task_list){//根据时间的先后顺序对tasklist里的东西做排序
    int n = task_list.size();
        if (n <= 1) return task_list;
        for (int i = 0; i < n - 1; ++i) {
            bool swapped = false;                
            for (int j = 0; j < n - 1 - i; ++j) {
                string time1 = getTime(task_list[j].getReminderTime());
                string time2 = getTime(task_list[j+1].getReminderTime());
                if (time1 < time2) {                    
                    swap(task_list[j], task_list[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;                  
        }
        return task_list;    
}
//实现taskmanager
TaskManager::TaskManager(){}

TaskManager::TaskManager(const string& username){
    this->username = username;
}
void TaskManager::setReminded(int index){//设置某个任务的提醒状态为已提醒
    if (index < 0 || index >= this->task_list.size()) {
        cout << "Index out of range." << endl;
        return;
    }
    this->task_list[index].setReminded();

}
bool TaskManager::addTask(const Task& task){//todo:新建一个task对象，pushback到队列之后，最后保存到文件里。分情况处理成功/失败，返回相应的bool值
    if (isUnique(task)){
        this->task_list.push_back(task);
        saveToFile();
        return true;
    }
    return false;
}

bool TaskManager::deleteTask(const string& task_id){//todo:遍历一遍任务队列，把目标id删掉，返回相应的bool值,**我觉得这里的存储方式应该是覆盖存储**
    for (int i=0;i<this->task_list.size();i++){
        if (this->task_list[i].getId() == task_id){
            this->task_list.erase(task_list.begin()+i);
            saveToFile();
            return true;//因为id是唯一的，我们直接在这里做返回
        }
    }
    return false;
}

vector<Task> TaskManager::getTasksByDate(const string& date){//todo:在任务队列里查找那些具有目标日期的；返回一个存结果的vector;结果最好是排过序的，按照时间
    vector<Task> result;
    for (int i=0;i<this->task_list.size();i++){
        if (getDate(this->task_list[i].getReminderTime()) == date){
            result.push_back(task_list[i]);
        }
    }
    return rankByTime(result);
    
}

vector<Task> TaskManager::get_task_list() const{
    return task_list;
}

void TaskManager::showAllTasks() const{//todo:打印所有任务
    if (task_list.empty()){
        cout << "No tasks available." << endl;
        return;
    }
    for (int i=0;i<task_list.size();i++){
        cout << task_list[i].getId() << " " << task_list[i].getName() << " " << task_list[i].getStartTime() << " " << task_list[i].getReminderTime() << endl;
    }
}

void TaskManager::loadFromFile(){//todo:把username和"_tasks.txt"拼接成一个文件名，读取这个用户的所有任务，存到类的属性里面,如果没有这个文件的话创建一个
    ofstream check_file("./data/"+this->username+"_tasks.txt", ios::app);//如果文件存在的话，app模式保证不会覆盖掉原文件；如果文件不存在的话，它就会创建一个
    check_file.close();
    ifstream fin("./data/"+this->username+"_tasks.txt");
    Task t;
    string line;
    if (fin){
        while(getline(fin, line)){//按行读入并加载
            t = Task::deserialize(line);
            this->task_list.push_back(t);
        }
    }
    fin.close();
}

void TaskManager::saveToFile() const{
    ofstream fout("./data/"+this->username+"_tasks.txt");
    string line;
    for (int i=0;i<this->task_list.size();i++){
        line = task_list[i].serialize();
        fout << line << endl;
    }
    fout.close();
}

bool TaskManager::isUnique(const Task& task){//遍历list，先比较任务名，如果任务名相同再比较开始时间，如果都相同则返回否
    for (int i=0;i<this->task_list.size();i++){
        if (this->task_list[i].getName() == task.getName()){
            if (this->task_list[i].getStartTime() == task.getStartTime()) return false;
            return true;
        } 
    }
    return true;
}





bool TaskManager::voice2task(const string& voice_file){//根据传入的音频文件的内容，向队列里添加一个task对象
    Task t;
    string cmd_raw;
    string cmd_parsed;
    string whisper_prompt = "whisper ./data/" + voice_file + " --language Chinese --model base --output_format txt --output_dir ./data";
    //string whisper_prompt = "whisper ./data/test1.mp3 --language Chinese --model tiny --output_format txt --output_dir ./data";
    system(whisper_prompt.c_str());
    system("tr -d '\n' < ./data/record.txt > ./data/record_update.txt"); //把whisper生成的文本转换为一行，方便getline读取
    ifstream fin("./data/record_update.txt");
    if (fin && fin.peek() != EOF){ //如果语音内容为空，则返回
        getline(fin, cmd_raw);
    }
    else return false;
    fin.close();
    string parser_prompt = "/home/noraneko/.pyenv/shims/python3 cmd_parser.py "+cmd_raw+" "+getCurrentTime();
    system(parser_prompt.c_str());//这里这个system不能直接把string对象传进去，所以加了一步转换
    ifstream fin2("./data/cmd_parsed.txt");
    if (fin2 && fin2.peek()!='0'){ //deepseek判断任务无法识别时，会返回0作标识，读取到0说明任务识别失败。
        getline(fin2,cmd_parsed);
    }
    else return false;
    string cmd=generateId(cmd_parsed)+","+cmd_parsed;
    cout<<"cmd_parsed: "<<cmd<<endl; //加上id才能正确读取
    t = Task::deserialize(cmd);
    addTask(t);
    return true;
}

void TaskManager::setName(const std::string& id, const std::string& new_name){
    for (int i=0;i<task_list.size();i++){
        if (task_list[i].getId() == id){
            task_list[i].setName(new_name);
        }
    }
}
void TaskManager::setStartTime(const std::string& id, const std::string& new_start_time){
    for (int i=0;i<task_list.size();i++){
        if (task_list[i].getId() == id){
            task_list[i].setStartTime(new_start_time);
        }
    }
}
void TaskManager::setReminderTime(const std::string& id, const std::string& new_reminder_time){
    for (int i=0;i<task_list.size();i++){
        if (task_list[i].getId() == id){
            task_list[i].setReminderTime(new_reminder_time);
        }
    }
}
void TaskManager::setPriority(const std::string& id, Priority p){
    for (int i=0;i<task_list.size();i++){
        if (task_list[i].getId() == id){
            task_list[i].setPriority(p);
        }
    }
}
void TaskManager::setCategory(const std::string& id, Category c){
    for (int i=0;i<task_list.size();i++){
        if (task_list[i].getId() == id){
            task_list[i].setCategory(c);
        }
    }
}

Task TaskManager::getTask(const std::string& id){
    Task result;
    for (int i=0;i<task_list.size();i++){
        if (task_list[i].getId() == id){
            result = task_list[i];
            return result;
        }
    }
    return result;
}
