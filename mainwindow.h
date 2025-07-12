#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <vector>

#include "task_manager.h"
#include "addtask_dialog.h"
#include "task.h"
#include "reminder.h"
#include "ring_window.h"
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(const std::string &user, QWidget *parent = nullptr)
        : QMainWindow(parent)
        , tm(user)
        , myreminder(&tm)
    {
        setWindowTitle("MySchedule - " + QString::fromStdString(user));
        myreminder.start();
        // —— 表格
        table = new QTableWidget(0, 6, this);
        QStringList headers = { "ID", "名称", "开始时间","提醒时间", "优先级", "分类" };
        table->setHorizontalHeaderLabels(headers);
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // —— 按钮
        btnAdd = new QPushButton("添加任务");
        btnDel = new QPushButton("删除任务");
        
        auto *btnBar = new QHBoxLayout;
        btnBar->addWidget(btnAdd);
        btnBar->addWidget(btnDel);

        auto *lay = new QVBoxLayout;
        lay->addWidget(table);
        lay->addLayout(btnBar);

        auto *cw = new QWidget;
        cw->setLayout(lay);
        setCentralWidget(cw);
        resize(1500, 1000);

        // —— 绑定 & 加载
        tm.loadFromFile();
        refreshTable();


        connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAdd);
        connect(btnDel, &QPushButton::clicked, this, &MainWindow::onDel);
    }

private slots:
    void onAdd() {
        AddTaskDialog dlg(this);
        if (dlg.exec() != QDialog::Accepted)
            return;

        Task t = dlg.buildTask();
        if (!tm.addTask(t)) {
            QMessageBox::warning(this, "冲突", "该时间已有同名称任务");
            return;
        }
        tm.saveToFile();
        refreshTable();
    }

    void onDel() {
        auto sel = table->selectedItems();
        if (sel.isEmpty()) return;

        QString id = sel.at(0)->text();  // 第0列是ID
        if (QMessageBox::question(this, "确认删除", "删除选中任务？")
            != QMessageBox::Yes)
            return;

        tm.deleteTask(id.toStdString());
        tm.saveToFile();
        refreshTable();

    }

private:
    void refreshTable() {
        const auto &tasks = tm.get_task_list();  // 全部
        table->setRowCount(static_cast<int>(tasks.size()));
        for (int row = 0; row < tasks.size(); ++row) {
            const auto &t = tasks[row];
            table->setItem(row, 0,
                           new QTableWidgetItem(QString::fromStdString(t.getId())));
            table->setItem(row, 1,
                           new QTableWidgetItem(QString::fromStdString(t.getName())));
            table->setItem(row, 2,
                           new QTableWidgetItem(QString::fromStdString(t.getStartTime())));
            table->setItem(row, 3,
                           new QTableWidgetItem(QString::fromStdString(t.getReminderTime())));
            table->setItem(row, 4,
                           new QTableWidgetItem(QString::fromStdString(priorityToString(t.priority))));
            table->setItem(row, 5,
                           new QTableWidgetItem(QString::fromStdString(categoryToString(t.category))));

        }
    }

    // — 控件
    QTableWidget *table;
    QPushButton  *btnAdd;
    QPushButton  *btnDel;

    // — 数据
    TaskManager tm;
    Reminder myreminder;
};
