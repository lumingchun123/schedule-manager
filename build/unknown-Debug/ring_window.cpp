#include "ring_window.h"

// 静态成员变量初始化
QString AlarmRing::musicFile = "./data/ring.mp3";
AlarmRing* AlarmRing::currentAlarm = nullptr;

// 构造函数
AlarmRing::AlarmRing(QWidget *parent, const QString &basetitle, const QString &time, int snoozeCount)
    : QDialog(parent), musicPid(-1), basetitle(basetitle), time(time), snoozeCount(snoozeCount) {
    setWindowTitle("闹钟提醒");
    resize(800, 400);

    QString displayTitle = basetitle;
    if (snoozeCount > 0) {
        displayTitle += QString(" (SNOOZE x%1)").arg(snoozeCount);
    }

    // 显示任务标题和时间
    QLabel *labelTitle = new QLabel("任务: " + displayTitle, this);
    QLabel *labelTime = new QLabel("开始时间: " + time, this);
    labelTitle->setFont(QFont(labelTitle->font().family(), 24, QFont::Bold));
    labelTime->setFont(QFont(labelTime->font().family(), 18));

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
}

// 析构函数
AlarmRing::~AlarmRing() {
    stopMusic();
    if (currentAlarm == this) {
        currentAlarm = nullptr;
    }
}

// 启动闹钟窗口
void AlarmRing::start(int delayMs, const QString &basetitle, const QString &time, int snoozeCount) {
    auto showAlarm = [basetitle, time, snoozeCount]() {
        if (currentAlarm) {
            currentAlarm->close();
            currentAlarm->deleteLater();
        }
        currentAlarm = new AlarmRing(nullptr, basetitle, time, snoozeCount);
        currentAlarm->show();
    };

    if (delayMs > 0) {
        QTimer::singleShot(delayMs, showAlarm);
    } else {
        showAlarm();
    }
}

// 播放音乐
void AlarmRing::playMusic() {
    if (musicPid > 0) {
        stopMusic();
    }

    musicPid = fork();
    if (musicPid == 0) { // 子进程
        execlp("mpg123", "mpg123", "--quiet", musicFile.toUtf8().constData(), nullptr);
        _exit(1); // 播放失败则退出
    }
}

// 停止音乐
void AlarmRing::stopMusic() {
    if (musicPid > 0) {
        kill(musicPid, SIGKILL);
        waitpid(musicPid, nullptr, 0);
        musicPid = -1;
    }
}

// 贪睡按钮槽函数
void AlarmRing::onSnooze() {
    stopMusic();
    this->close();
    AlarmRing::start(3000, this->basetitle, this->time, this->snoozeCount + 1); // 贪睡 1 分钟
}

// 关闭闹钟按钮槽函数
void AlarmRing::onDismiss() {
    stopMusic();
    this->close();
}

// 重载窗口关闭事件
void AlarmRing::closeEvent(QCloseEvent *event) {
    stopMusic();
    QWidget::closeEvent(event);
}

