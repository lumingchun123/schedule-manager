#ifndef REMINDER_H
#define REMINDER_H
#include "task_manager.h"
#include <thread>
#include <mutex>
#include <iostream>
#include <thread>
#include <vector>
#include <cstdlib>
class Reminder{
private:
    TaskManager* tm;
    bool running;
    std::thread worker;
    void run();
    
public:
    static std::mutex cout_mutex;
    Reminder();
    Reminder(TaskManager* taskmanager);
    void start();
    void stop();

};

#endif