#include "voice_control_window.h"
#include <QVBoxLayout>
#include <QDateTime>
#include <QDir>

VoiceControlWindow::VoiceControlWindow(QWidget *parent): QDialog(parent), isRecording(false), recordProcess(nullptr) {
    this->setWindowTitle("Voice Control Window");
    this->resize(600, 300);

    recordButton = new QPushButton("开始录音", this);
    backButton = new QPushButton("返回", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(recordButton);
    layout->addWidget(backButton);

    connect(recordButton, &QPushButton::clicked, this, &VoiceControlWindow::onRecordButtonClicked);
    connect(backButton, &QPushButton::clicked, this, &VoiceControlWindow::onBackButtonClicked);
}

void VoiceControlWindow::onRecordButtonClicked() {
    if (!isRecording) {
        // 开始录音
        QString fileName = "./data/record";
        recordProcess = new QProcess(this);
        QStringList arguments;
        arguments << "-f" << "cd" << "-t" << "wav" << fileName; //强制覆盖已有的record文件
        recordProcess->start("arecord", arguments);

        recordButton->setText("结束录音");
        isRecording = true;
    } else {
        // 结束录音
        if (recordProcess) {
            recordProcess->terminate();
            recordProcess->waitForFinished();
            delete recordProcess;
            recordProcess = nullptr;
        }
        recordButton->setText("开始录音");
        isRecording = false;
    }
}

void VoiceControlWindow::onBackButtonClicked() {
    this->close();
}
