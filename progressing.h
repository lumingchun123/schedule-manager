#ifndef PROGRESSING_H
#define PROGRESSING_H
#pragma once
#include <QDialog>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QLabel>
class ProgressDialog : public QDialog {
    Q_OBJECT
public:
    explicit ProgressDialog(QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("进度");
        resize(600, 200);
        QLabel *label = new QLabel("正在处理语音文件，请稍候...", this);
        progressBar = new QProgressBar(this);
        progressBar->setRange(0, 100);
        progressBar->setValue(0);

        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addWidget(label);
        layout->addWidget(progressBar);
        setLayout(layout);
    }

    void updateProgress(int value) {
        progressBar->setValue(value);
    }

private:
    QProgressBar *progressBar;
};

#endif // PROGRESSING_H
