#ifndef REMINDER_H
#define REMINDER_H
#include "task_manager.h"
#include <thread>
#include <mutex>
#include <iostream>
#include <thread>
#include <vector>
#include <cstdlib>
#include <mutex>
#include <QApplication>
#include<QDebug>
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>
#include <QObject>
#include <QTimer>
#include <QWidget>
#include <QProcess>
#include <QCloseEvent>
#include "ring_window.h"
class Reminder  {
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
    void showTaskReminder(int i);
    void checkMessageBoxStatus();
signals:
    void remindTriggered();  // 通知主线程响铃
};

#endif




