#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include "task.h"            // 你已有的 Task 类

class AddTaskDialog : public QDialog
{
    Q_OBJECT
public:
    explicit AddTaskDialog(QWidget *parent = nullptr)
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

private:
    QLineEdit      *editName;
    QDateTimeEdit  *dtStart;
    QDateTimeEdit  *dtRemind;
    QComboBox      *comboPrio;
    QComboBox      *comboCat;
};
