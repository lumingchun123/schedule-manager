#ifndef VOICE_CONTROL_WINDOW_H
#define VOICE_CONTROL_WINDOW_H
#include <QVBoxLayout>
#include <QDateTime>
#include <QDir>
#include <QLabel>
#include <QWidget>
#include <QPushButton>
#include <QProcess>
#include <QDialog>
#include "task_manager.h"
using namespace std;

class VoiceControlWindow : public QDialog{
    Q_OBJECT

public:
    explicit VoiceControlWindow(QWidget *parent = nullptr , TaskManager *tm=NULL);

private slots:
    void onRecordButtonClicked();
    void onBackButtonClicked();

private:
    QPushButton *recordButton;
    QPushButton *backButton;
    bool isRecording;
    QProcess *recordProcess;
    TaskManager *tm;
signals:
    void recordingFinished();
};

#endif
