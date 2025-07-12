#pragma once
#include <QWidget>
#include <QString>
#include <QDialog>
class QVBoxLayout;
class QPushButton;

class AlarmRing : public QDialog {
    Q_OBJECT
public:
    explicit AlarmRing(QWidget *parent = nullptr);
    ~AlarmRing();

    static void start(int delayMs = 0);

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

    pid_t musicPid{-1};
    static QString musicFile;
    static AlarmRing* currentAlarm;
};

