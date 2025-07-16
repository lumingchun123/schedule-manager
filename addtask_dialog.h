#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include "task.h"            // 已有的 Task 类

class AddTaskDialog : public QDialog //继承自 QDialog 类
{
    Q_OBJECT
public:
    explicit AddTaskDialog(QWidget *parent = nullptr) //explicit 不允许隐式转换，构造函数构造出一个对话框
        : QDialog(parent)
    {
        setWindowTitle("添加任务");
        auto *form = new QFormLayout;

        editName   = new QLineEdit;      form->addRow("任务名称", editName);
        dtStart    = new QDateTimeEdit(QDateTime::currentDateTime());
        dtStart->setDisplayFormat("yyyy-MM-dd HH:mm");
        form->addRow("开始时间", dtStart);

        dtRemind   = new QDateTimeEdit(QDateTime::currentDateTime());
        dtRemind->setDisplayFormat("yyyy-MM-dd HH:mm");
        form->addRow("提醒时间", dtRemind);

        comboPrio  = new QComboBox;  comboPrio->addItems({"High", "Medium", "Low"});
        form->addRow("优先级", comboPrio);

        comboCat   = new QComboBox;  comboCat ->addItems({"Study", "Work", "Personal", "Health","Other"});
        form->addRow("分类", comboCat);

        auto *btnOk = new QPushButton("确定");
        connect(btnOk, &QPushButton::clicked, this, &AddTaskDialog::accept);

        auto *lay = new QVBoxLayout(this);
        lay->addLayout(form);
        lay->addWidget(btnOk);
        resize(1500, 700);
    }

    Task buildTask() const //构建一个 Task 对象
    {
        Task t(editName->text().toStdString(),
               dtStart ->dateTime().toString("yyyy-MM-dd HH:mm").toStdString(),
               dtRemind->dateTime().toString("yyyy-MM-dd HH:mm").toStdString()
               );
        t.priority = stringToPriority(comboPrio->currentText().toStdString()); 
        //comboPrio 是一个下拉框，获取当前选中的文本并转换为 Priority 枚举类型
        t.category = stringToCategory(comboCat->currentText().toStdString());
        return t;
    }

public:
    QLineEdit      *editName;
    QDateTimeEdit  *dtStart;
    QDateTimeEdit  *dtRemind;
    QComboBox      *comboPrio;
    QComboBox      *comboCat;
};

class ChangeTaskDialog : public QDialog //更改任务的实现与添加任务类似
{
    Q_OBJECT
public:
    explicit ChangeTaskDialog(const Task& task_to_change, QWidget *parent = nullptr)
        : QDialog(parent)
    {
        std::string init_id = task_to_change.getId();
        std::string init_name = task_to_change.getName();
        std::string init_start = task_to_change.getStartTime();
        std::string init_reminder = task_to_change.getReminderTime();
        Priority init_priority = task_to_change.priority;
        Category init_category = task_to_change.category;

        setWindowTitle("更改任务");
        auto *form = new QFormLayout;

        editName   = new QLineEdit;      form->addRow("任务名称", editName);
        editName->setText(QString::fromStdString(init_name));
        dtStart    = new QDateTimeEdit(QDateTime::currentDateTime());
        QDateTime dt1 = QDateTime::fromString(//把这个输入框的初始值设置为原来任务的值
            QString::fromStdString(init_start),
            "yyyy-MM-dd HH:mm"
            );
        dtStart->setDateTime(dt1);
        dtStart->setDisplayFormat("yyyy-MM-dd HH:mm");
        form->addRow("开始时间", dtStart);

        dtRemind   = new QDateTimeEdit(QDateTime::currentDateTime());
        QDateTime dt2 = QDateTime::fromString(//把这个输入框的初始值设置为原来任务的值
            QString::fromStdString(init_reminder),
            "yyyy-MM-dd HH:mm"
            );
        dtRemind->setDateTime(dt2);
        dtRemind->setDisplayFormat("yyyy-MM-dd HH:mm");
        form->addRow("提醒时间", dtRemind);

        comboPrio  = new QComboBox;  comboPrio->addItems({"High", "Medium", "Low"});
        comboPrio->setCurrentIndex(static_cast<int>(init_priority));
        form->addRow("优先级", comboPrio);

        comboCat   = new QComboBox;  comboCat ->addItems({"Study", "Work", "Personal", "Health","Other"});
        comboCat->setCurrentIndex(static_cast<int>(init_category));
        form->addRow("分类", comboCat);

        auto *btnOk = new QPushButton("确定");
        connect(btnOk, &QPushButton::clicked, this, &AddTaskDialog::accept);

        auto *lay = new QVBoxLayout(this);
        lay->addLayout(form);
        lay->addWidget(btnOk);
        resize(1500, 700);
    }

    Task buildTask() const
    {
        Task t(editName->text().toStdString(),
               dtStart ->dateTime().toString("yyyy-MM-dd HH:mm").toStdString(),
               dtRemind->dateTime().toString("yyyy-MM-dd HH:mm").toStdString()
               );
        t.priority = stringToPriority(comboPrio->currentText().toStdString());
        t.category = stringToCategory(comboCat->currentText().toStdString());

        return t;
    }

public:
    QLineEdit      *editName;
    QDateTimeEdit  *dtStart;
    QDateTimeEdit  *dtRemind;
    QComboBox      *comboPrio;
    QComboBox      *comboCat;
};


