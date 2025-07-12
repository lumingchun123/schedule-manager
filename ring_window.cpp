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
QString AlarmRing::musicFile = "./data/ring.mp3";
AlarmRing* AlarmRing::currentAlarm = nullptr;

AlarmRing::AlarmRing(QWidget *parent, const QString& title, const QString& time)
    : QDialog(parent), musicPid(-1) {
    setWindowTitle("闹钟提醒");
    resize(800, 400);
    QLabel *labelTitle = new QLabel("任务: " + title, this);
    QLabel *labelTime = new QLabel("开始时间: " + time, this);
    labelTitle->setFont(QFont(labelTitle->font().family(), 24, QFont::Bold));
    labelTime->setFont(QFont(labelTitle->font().family(), 18));



    layout = new QVBoxLayout(this);
    btnSnooze = new QPushButton("贪睡 1 分钟", this);
    btnDismiss = new QPushButton("关闭闹钟", this);
    layout->addWidget(labelTitle);
    layout->addWidget(labelTime);
    layout->addWidget(btnSnooze);
    layout->addWidget(btnDismiss);

    connect(btnSnooze, &QPushButton::clicked, this, &AlarmRing::onSnooze);
    connect(btnDismiss, &QPushButton::clicked, this, &AlarmRing::onDismiss);

    playMusic();
    qDebug() << "AlarmRing created";
}

AlarmRing::~AlarmRing() {
    stopMusic();
    if (currentAlarm == this) {
        currentAlarm = nullptr;
    }
    qDebug() << "AlarmRing destroyed";
}

void AlarmRing::start(int delayMs, const QString& title, const QString& time) {
    if (delayMs > 0) {
        QTimer::singleShot(delayMs, [title,time]() {
            if (currentAlarm) {
                currentAlarm->close();
                currentAlarm->deleteLater();
            }
            currentAlarm = new AlarmRing(nullptr,title, time);
            currentAlarm->show();
        });
    } else {
        if (currentAlarm) {
            currentAlarm->close();
            currentAlarm->deleteLater();
        }
        currentAlarm = new AlarmRing(nullptr,title, time);
        currentAlarm->show();
    }
}

void AlarmRing::playMusic() {
    if (musicPid > 0) {
        stopMusic();
    }

    musicPid = fork();
    if (musicPid == 0) {
        execlp("mpg123", "mpg123", "--quiet", musicFile.toUtf8().constData(), nullptr);
        _exit(1);
    } else if (musicPid < 0) {
        qDebug() << "fork failed";
    } else {
        qDebug() << "Music started, pid:" << musicPid;
    }
}

void AlarmRing::stopMusic() {
    if (musicPid > 0) {
        qDebug() << "Stopping music, kill pid:" << musicPid;
        kill(musicPid, SIGKILL);
        waitpid(musicPid, nullptr, 0);
        musicPid = -1;
    }
}

void AlarmRing::onSnooze() {
    qDebug() << "Snooze clicked";
    stopMusic();
    this->close();
    AlarmRing::start(60000);
}

void AlarmRing::onDismiss() {
    qDebug() << "Dismiss clicked";
    stopMusic();
    this->close();
}

void AlarmRing::closeEvent(QCloseEvent *event) {
    qDebug() << "Window closed";
    stopMusic();
    QWidget::closeEvent(event);
}

