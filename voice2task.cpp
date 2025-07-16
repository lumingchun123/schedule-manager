#include "task.h"
#include "task_manager.h"
#include "voice2task.h"
#include "crypto.h"
#include<QDebug>
using namespace std;
Worker::Worker(QObject *parent,TaskManager *tmp)
    : QObject(parent),tm(tmp){

}

void Worker::voice2task(const QString &voiceFile) {
    Task t;
    string cmd_raw;
    string cmd_parsed;
    string voice_file = voiceFile.toStdString();

    emit progressChanged(10);

    string whisper_prompt = "whisper ./data/" + voice_file +
                            " --language Chinese --model base --output_format txt --output_dir ./data";
    emit progressChanged(30); // 进度更新
    // 调用whisper命令行工具进行语音识别

    system(whisper_prompt.c_str());
    emit progressChanged(50); 

    system("tr -d '\n' < ./data/record.txt > ./data/record_update.txt");
    ifstream fin("./data/record_update.txt");
    if (fin && fin.peek() != EOF){
        getline(fin, cmd_raw);
    }
    else {
        emit finished(false);
        return;
    }
    fin.close();
    emit progressChanged(60);

    string parser_prompt = "/home/noraneko/.pyenv/shims/python3 cmd_parser.py " + cmd_raw + " " + getCurrentTime();
    system(parser_prompt.c_str());
    emit progressChanged(80);

    ifstream fin2("./data/cmd_parsed.txt");
    if (fin2 && fin2.peek() != '0'){
        getline(fin2, cmd_parsed);
    }
    else {
        emit finished(false);
        return;
    }
    fin2.close();

    string cmd = generateId(cmd_parsed) + "," + cmd_parsed;
    cout << "cmd_parsed: " << cmd << endl;

    t = Task::deserialize(cmd);
    tm->addTask(t);

    emit progressChanged(100);
    emit finished(true);
}
void Worker:: doWork(){
    voice2task("record.wav");
}
