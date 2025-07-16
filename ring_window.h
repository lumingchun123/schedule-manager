
#pragma once
#include <QWidget>
#include <QString>
#include <QDialog>
#include <QVBoxLayout>
#include <QPushButton>
#include <QTimer>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <QCloseEvent>
#include <QDebug>
#include <QLabel>

class AlarmRing : public QDialog {
    Q_OBJECT
public:
    explicit AlarmRing(QWidget *parent = nullptr, const QString &basetitle = "", const QString &time = "", int snoozeCount = 0);
    ~AlarmRing();

    static void start(int delayMs = 0, const QString &basetitle = "", const QString &time = "", int snoozeCount = 0);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onSnooze();
    void onDismiss();

private:
    void playMusic();
    void stopMusic();

    QVBoxLayout *layout;
    QPushButton *btnSnooze;
    QPushButton *btnDismiss;

    pid_t musicPid = -1; // 音乐播放进程ID
    QString basetitle;   // 原始任务标题
    QString time;        // 任务时间
    int snoozeCount = 0; // 当前贪睡次数

    static QString musicFile;
    static AlarmRing *currentAlarm;
};


