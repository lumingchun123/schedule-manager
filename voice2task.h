#ifndef VOICE2TASK_H
#define VOICE2TASK_H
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

signals:
    void progressChanged(int value);  // 进度通知
    void finished(bool success);      // 完成通知

public slots:
    void voice2task(const QString &voiceFile);
    void doWork(); //为了实现定时，设计一个无参数的包裹函数
private:
    TaskManager* tm;
};
#endif
