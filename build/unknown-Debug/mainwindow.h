#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <vector>
#include <QFileInfo>
#include <QDebug>
#include "task_manager.h"
#include "addtask_dialog.h"
#include "task.h"
#include "reminder.h"
#include <iostream>
#include <unistd.h>
#include <signal.h>
#include "progressing.h"
#include "ring_window.h"
#include "voice_control_window.h"
#include "voice2task.h"
#include <QProgressBar>
#include <QTimer>
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
        explicit MainWindow(const std::string &user, QWidget *parent = nullptr)
        : QMainWindow(parent)
        , tm(user)
        , myreminder(&tm)
    {
        setWindowTitle("MySchedule - " + QString::fromStdString(user));
        myreminder.start(); //提醒线程在整个任务开始就启动
        // —— 表格
        table = new QTableWidget(0, 6, this);
        QStringList headers = { "ID", "名称", "开始时间","提醒时间", "优先级", "分类" };
        table->setHorizontalHeaderLabels(headers);
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // —— 按钮
        btnAdd = new QPushButton("添加任务");
        btnDel = new QPushButton("删除任务");
        btnChange = new QPushButton("更改任务");
        QPushButton *btnVoice = new QPushButton("语音输入(Beta)");
        auto *btnBar = new QHBoxLayout;
        btnBar->addWidget(btnAdd);
        btnBar->addWidget(btnDel);
        btnBar->addWidget(btnChange);
        btnBar->addWidget(btnVoice);

        auto *lay = new QVBoxLayout;
        lay->addWidget(table);
        lay->addLayout(btnBar);

        auto *cw = new QWidget;
        cw->setLayout(lay);
        setCentralWidget(cw);
        resize(1500, 1000);

        // —— 绑定 & 加载
        tm.loadFromFile();
        refreshTable();

        connect(btnVoice, &QPushButton::clicked, this, &MainWindow::onVoice);
        connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAdd);
        connect(btnDel, &QPushButton::clicked, this, &MainWindow::onDel);
        connect(btnChange, &QPushButton::clicked, this, &MainWindow::onChange);

    }

private slots:
    void onAdd() {
        AddTaskDialog dlg(this); //以当前窗口为父窗口创建一个添加任务对话框
        if (dlg.exec() != QDialog::Accepted)
            return;
        QString name = dlg.editName->text().trimmed(); //输入对话框中的第一项，用trimmed去掉空格后返回
        if (name.isEmpty()) {
            QMessageBox::warning(this, "错误", "任务名称不能为空！");
            return;
        }
        else if(name.contains(',') || name.contains('，')){
            QMessageBox::warning(this, "错误", "任务名称不能包含逗号！"); //防止任务名中有逗号影响deserialize执行
            return;
        }

        Task t = dlg.buildTask();
        if (!tm.addTask(t)) {
            QMessageBox::warning(this, "冲突", "该时间已有同名称任务");
            return;
        }
        tm.saveToFile();
        refreshTable();
    }
    void onVoice(){
        VoiceControlWindow vcw(this);
        vcw.exec();  //弹出语音控制窗口
        QFileInfo fileInfo("./data/record.wav");
        if (fileInfo.exists()) {
            QDateTime lastModified = fileInfo.lastModified();
            // 检查是否在最近5秒内修改，若修改认为新录音已更新
            if (lastModified.secsTo(QDateTime::currentDateTime()) < 5) {
                /*if(tm.voice2task("record.wav")){
                    refreshTable();
                    QMessageBox::information(this, "完成", "语音任务上传成功！");
                    return;}
                else {
                    QMessageBox::warning(this, "错误", "识别语音内容失败，请检查麦克风可用性后重试！");
                    return;} */ 
                //单线程处理产生卡顿，改为多线程处理
                Worker *worker = new Worker(nullptr,&tm); //worker类在voice2task.h中定义，是专门为处理多线程语音转文字而开辟的
                QThread *thread = new QThread; // 创建一个新线程
                ProgressDialog *progressDialog = new ProgressDialog(this); // 创建进度对话框
                worker->moveToThread(thread); 
                connect(thread, &QThread::started, worker, &Worker::doWork);
                connect(worker, &Worker::finished, thread, &QThread::quit);
                connect(thread, &QThread::finished, worker, &QObject::deleteLater);
                connect(thread, &QThread::finished, thread, &QObject::deleteLater);

                // 更新进度
                connect(worker, &Worker::progressChanged, progressDialog, &ProgressDialog::updateProgress);//发送者-信号-接收者-槽函数
                QTimer *timer = new QTimer;
                timer->setSingleShot(true); // 只触发一次
                timer->start(20000);          // !这里设置5秒超时，仅为演示作用，实际处理应设置为20-30秒无响应再提示超时。
                
                connect(worker, &Worker::finished, this, [this, progressDialog, thread](bool success) { //worker发射 finished信号时执行的操作
                    //定义了一个lambda函数，接收一个bool类型的参数success进行关闭线程和窗口操作
                    progressDialog->close();
                    progressDialog->deleteLater();
                    thread->quit();
                    thread->wait(); 
                    //修改：不加wait会导致线程未结束就删除了worker对象，可能引发崩溃
                    if (success) {
                        QMessageBox::information(this, "成功", "任务已添加！");
                        refreshTable();
                    } else {
                        QMessageBox::warning(this, "失败", "未识别到有效内容,请检查麦克风可用性后重试。");
                    }
                });// 完成时的操作
                QObject::connect(timer, &QTimer::timeout, [thread, worker, progressDialog]() { //QTimer超时后执行的操作
                    //如果线程还在运行，关闭进度对话框并提示超时
                    if (thread->isRunning()) {
                        progressDialog->close();
                        QMessageBox::warning(nullptr, "失败", "语音处理超时,请注意不要输入太长的音频。");
                        thread->quit();
                    }
                });
                //以上是连接信号和槽函数的部分
                //开始线程处理语音文件
                thread->start();
                progressDialog->show();

                QMetaObject::invokeMethod(worker, "voice2task",
                                          Q_ARG(QString, QString::fromStdString("record.wav")));
           // 从主线程通知worker开始处理语音文件
                                        }

        }}
    void onDel() {
        auto sel = table->selectedItems();
        if (sel.isEmpty()) return;

        QString id = sel.at(0)->text();  // 第0列是ID
        if (QMessageBox::question(this, "确认删除", "删除选中任务？")
            != QMessageBox::Yes)
            return;

        tm.deleteTask(id.toStdString());
        tm.saveToFile();
        refreshTable();
    }

    void onChange(){
        //获取选中任务的id，方便后期做修改
        auto sel = table->selectedItems();
        if (sel.isEmpty()) {
            QMessageBox::warning(this, "错误", "请先选中一个任务！");
            return;
        }
        std::string id = sel.at(0)->text().toStdString();
        Task task_to_change = tm.getTask(id);

        ChangeTaskDialog dlg = ChangeTaskDialog(task_to_change, this);
        if (dlg.exec() != QDialog::Accepted)
            return;

        std::string new_name = dlg.editName->text().toStdString();
        std::string new_start_time = dlg.dtStart->dateTime().toString("yyyy-MM-dd HH:mm").toStdString();
        std::string new_reminder_time = dlg.dtRemind->dateTime().toString("yyyy-MM-dd HH:mm").toStdString();
        Priority new_priority = stringToPriority(dlg.comboPrio->currentText().toStdString());
        Category new_category = stringToCategory(dlg.comboCat->currentText().toStdString());
        QString name = dlg.editName->text().trimmed(); //输入对话框中的第一项，用trimmed去掉空格后返回
        if (name.isEmpty()) {
            QMessageBox::warning(this, "错误", "任务名称不能为空！");
            return;
        }
        else if(name.contains(',') || name.contains('，')){
            QMessageBox::warning(this, "错误", "任务名称不能包含逗号！");
            return;
        }
        tm.setName(id, new_name);
        tm.setStartTime(id, new_start_time);
        tm.setReminderTime(id, new_reminder_time);
        tm.setCategory(id, new_category);
        tm.setPriority(id, new_priority); //直接通过tm对象修改任务的属性
        tm.saveToFile();
        refreshTable();


    }

private:
    void refreshTable() { //刷新任务列表
        const auto &tasks = tm.get_task_list();  // 全部
        table->setRowCount(static_cast<int>(tasks.size()));
        for (int row = 0; row < tasks.size(); ++row) {
            const auto &t = tasks[row];
            table->setItem(row, 0,
                           new QTableWidgetItem(QString::fromStdString(t.getId())));
            table->setItem(row, 1,
                           new QTableWidgetItem(QString::fromStdString(t.getName())));
            table->setItem(row, 2,
                           new QTableWidgetItem(QString::fromStdString(t.getStartTime())));
            table->setItem(row, 3,
                           new QTableWidgetItem(QString::fromStdString(t.getReminderTime())));
            table->setItem(row, 4,
                           new QTableWidgetItem(QString::fromStdString(priorityToString(t.priority))));
            table->setItem(row, 5,
                           new QTableWidgetItem(QString::fromStdString(categoryToString(t.category))));

        }
    }

    // — 控件
    QTableWidget *table;
    QPushButton  *btnAdd;
    QPushButton  *btnDel;
    QPushButton *btnChange;
    // — 数据
    TaskManager tm;
    Reminder myreminder;
};
