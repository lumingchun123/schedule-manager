#pragma once
#include <QWidget>
#include <QString>
#include <QDialog>
#include <string>
class QVBoxLayout;
class QPushButton;

class AlarmRing : public QDialog {
    Q_OBJECT
public:
    explicit AlarmRing(QWidget *parent = nullptr, const QString& title="", const QString& time="");
    ~AlarmRing();

    static void start(int delayMs = 0, const QString& title="", const QString& time="");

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

    pid_t musicPid=-1; // 音乐播放进程ID
    static QString musicFile;
    static AlarmRing* currentAlarm;
};

