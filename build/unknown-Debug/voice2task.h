#ifndef VOICE2TASK_H
#define VOICE2TASK_H
//这部分是为了把语音转任务过程单独封装入一个QObject类，方便使用Qt进行线程管理
#include "task_manager.h"
#include <QObject>
#include <QString>
#include <QThread>
#include <QProcess>
#include <fstream>
#include <iostream>
class Worker : public QObject {
    Q_OBJECT
public:
    explicit Worker(QObject *parent,TaskManager *tmp);

signals: //worker内部发生事件时通过信号通知主线程
    void progressChanged(int value);  // 进度通知
    void finished(bool success);      // 完成通知

public slots: //公共槽函数
    void voice2task(const QString &voiceFile);
    void doWork(); //为了实现定时，设计一个无参数的包裹函数
private:
    TaskManager* tm;
};
#endif
