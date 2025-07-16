#include "voice_control_window.h"
#include<QDebug>
VoiceControlWindow::VoiceControlWindow(QWidget *parent, TaskManager *tm): QDialog(parent), isRecording(false), recordProcess(nullptr),tm(tm) {
    this->setWindowTitle("语音输入模式(Beta)");
    this->resize(900, 450);

    recordButton = new QPushButton("开始录音", this);
    backButton = new QPushButton("返回", this);
    QLabel *label = new QLabel("语音输入模式：\n识别任务内容、种类和优先级，并自动录入。", this);
    label->setFont(QFont(label->font().family(), 15));
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(label);
    layout->addWidget(recordButton);
    layout->addWidget(backButton);

    connect(recordButton, &QPushButton::clicked, this, &VoiceControlWindow::onRecordButtonClicked);
    connect(backButton, &QPushButton::clicked, this, &VoiceControlWindow::onBackButtonClicked);
} //窗口构造函数，初始化按钮和布局

void VoiceControlWindow::onRecordButtonClicked() {
    if (!isRecording) {
        //开始录音
        QString fileName = "./data/record.wav";
        recordProcess = new QProcess(this);
        QStringList arguments;
        arguments << "-f" << "cd" << "-t" << "wav" << fileName;
        recordProcess->start("arecord", arguments);

        recordButton->setText("结束录音并提交");
        backButton->setEnabled(false);
        isRecording = true;
    } else {
        // 结束录音
        if (recordProcess) {
            recordProcess->terminate();
            recordProcess->waitForFinished();
            delete recordProcess;
            recordProcess = nullptr;
        }
        if (isRecording) { //
            emit recordingFinished();
            isRecording = false;
        }
        this->close();
    }
}


void VoiceControlWindow::onBackButtonClicked() { //回到主窗口
    this->close();
}
