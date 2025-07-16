#include "ring_window.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QTimer>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <QCloseEvent>
#include <QDebug>
#include <QString>
#include <QLabel>

// 静态成员变量初始化
QString AlarmRing::musicFile = "./data/ring.mp3";
AlarmRing* AlarmRing::currentAlarm = nullptr;

// 构造函数，初始化闹钟窗口
AlarmRing::AlarmRing(QWidget *parent, const QString& title, const QString& time)
    : QDialog(parent), musicPid(-1) {
    setWindowTitle("闹钟提醒");
    resize(800, 400);

    // 显示任务标题和时间
    QLabel *labelTitle = new QLabel("任务: " + title, this);
    QLabel *labelTime = new QLabel("开始时间: " + time, this);
    labelTitle->setFont(QFont(labelTitle->font().family(), 24, QFont::Bold));
    labelTime->setFont(QFont(labelTitle->font().family(), 18));

    // 布局和按钮
    layout = new QVBoxLayout(this);
    btnSnooze = new QPushButton("贪睡 1 分钟", this);
    btnDismiss = new QPushButton("关闭闹钟", this);
    layout->addWidget(labelTitle);
    layout->addWidget(labelTime);
    layout->addWidget(btnSnooze);
    layout->addWidget(btnDismiss);

    // 连接按钮信号与槽
    connect(btnSnooze, &QPushButton::clicked, this, &AlarmRing::onSnooze);
    connect(btnDismiss, &QPushButton::clicked, this, &AlarmRing::onDismiss);

    playMusic(); // 播放闹钟音乐
    qDebug() << "AlarmRing created";
}

// 析构函数，停止音乐并清理
AlarmRing::~AlarmRing() {
    stopMusic();
    if (currentAlarm == this) {
        currentAlarm = nullptr;
    }
    qDebug() << "AlarmRing destroyed";
}

// 启动闹钟窗口，支持延迟
void AlarmRing::start(int delayMs, const QString& title, const QString& time) {
    if (delayMs > 0) {
        // 延迟启动
        QTimer::singleShot(delayMs, [title,time]() {
            if (currentAlarm) {
                currentAlarm->close();
                currentAlarm->deleteLater();
            }
            currentAlarm = new AlarmRing(nullptr,title, time);
            currentAlarm->show();
        });
    } else {
        // 立即启动
        if (currentAlarm) {
            currentAlarm->close();
            currentAlarm->deleteLater();
        }
        currentAlarm = new AlarmRing(nullptr,title, time);
        currentAlarm->show();
    }
}

// 使用 mpg123 播放音乐
void AlarmRing::playMusic() {
    if (musicPid > 0) {
        stopMusic();
    }

    musicPid = fork(); // 创建子进程播放音乐，fork返回进程ID

    if (musicPid == 0) { //ID=0说明在子进程，启动音乐播放
        // 子进程执行音乐播放器
        execlp("mpg123", "mpg123", "--quiet", musicFile.toUtf8().constData(), nullptr);
        // execlp用一个新的程序替换当前进程，调用mpg123打开音频文件
        _exit(1); // 播放失败则退出
    } else if (musicPid < 0) {
        qDebug() << "fork failed";
    } else { //ID大于0说明在父进程，打印音乐播放进程ID
        qDebug() << "Music started, pid:" << musicPid;
    }
}

// 停止音乐播放
void AlarmRing::stopMusic() {
    if (musicPid > 0) {
        qDebug() << "Stopping music, kill pid:" << musicPid;
        kill(musicPid, SIGKILL);
        waitpid(musicPid, nullptr, 0);
        musicPid = -1;
    }
}

// 贪睡按钮槽函数
void AlarmRing::onSnooze() {
    qDebug() << "Snooze clicked";
    stopMusic();
    this->close();
    AlarmRing::start(60000); // 1分钟后再次响铃
}

// 关闭闹钟按钮槽函数
void AlarmRing::onDismiss() {
    qDebug() << "Dismiss clicked";
    stopMusic();
    this->close();
}

// 窗口关闭事件处理
void AlarmRing::closeEvent(QCloseEvent *event) {
    qDebug() << "Window closed";
    stopMusic();
    QWidget::closeEvent(event);
}
