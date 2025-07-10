#include "reminder.h"
#include "task_manager.h"
#include "task.h"
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

void ring(){
        while(true){
            cout << "\a"; //发出提示音
            this_thread::sleep_for(chrono::milliseconds(500)); //每隔500毫秒发出一次提示音
        }

}

Reminder::Reminder(){}
Reminder::Reminder(const TaskManager& taskmanager){
    this->tm = taskmanager;
    this->running = false;
}

void Reminder::run(){
    while (this->running == true){
        vector<Task> task_list = tm.get_task_list();
        if (!task_list.empty()){
            for (int i=0;i<task_list.size();i++){
                if (task_list[i].getReminderTime() == getCurrentTime()){
                    //cout << "reminder: " << task_list[i].getName() <<" at "<<task_list[i].getStartTime()<< " is close!" << endl << flush;
                    ring();
                }
            }
        }
    }
}

void Reminder::start(){
    if (this->running == true) return;
    this->worker = thread(&Reminder::run, this);//这里注意，第一个参数传进去的是类内run这个函数的地址,并且一定要用成员变量而不是局部变量保存这个线程
    this->running = true;
}

void Reminder::stop(){
    if (this->running == false) return;
    this->running = false;
    

}
