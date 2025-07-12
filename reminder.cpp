#include "reminder.h"
#include "task_manager.h"
#include <mutex>
#include <QApplication>
#include<QDebug>
#include "task.h"
using namespace std;
void ring(const char* filepath){
    string cmd = string("mpg123 ") + string(filepath); // 后台静音播放
    system(cmd.c_str());
}
void ring(){
    ring("./data/ring.mp3");
}

Reminder::Reminder(){}
Reminder::Reminder(TaskManager* taskmanager){
    this->tm = taskmanager;
    this->running = false;
}

void Reminder::run(){
    while (this->running ){
        vector<Task> task_list = tm->get_task_list();
        if (!task_list.empty()){
            for (int i=0;i<task_list.size();i++){
                if (task_list[i].getReminderTime() == getCurrentTime() && !task_list[i].getReminded()){//如果当前时间和任务的提醒时间相同，并且没有提醒过
                    tm -> setReminded(i); //设置任务为已提醒状态
                    string name= task_list[i].getName();
                    string starttime=task_list[i].getStartTime();
                    QMetaObject::invokeMethod(qApp, [name,starttime](){
                        qDebug()<< "ALARM REQUESTED";
                        AlarmRing::start(0,QString::fromStdString(name),QString::fromStdString(starttime));
                    }, Qt::QueuedConnection); //确保调用Alarmring是在主线程，不在主线程的调用会导致崩溃
                    }

                }

        }


        this_thread::sleep_for(chrono::seconds(1)); // Sleep for 1 second between checks
    }
}

void Reminder::start(){
    if (this->running == true) return;
     this->running = true;
    this->worker = thread(&Reminder::run, this);//这里注意，第一个参数传进去的是类内run这个函数的地址,并且一定要用成员变量而不是局部变量保存这个线程
}

void Reminder::stop(){
    if (this->running == false) return;
    this->running = false;

}


