# Please install OpenAI SDK first: `pip3 install openai`
import sys
from openai import OpenAI
if __name__ == "__main__":
    client = OpenAI(api_key="sk-c1981f39d7dd417e876d49ae0b12114a", base_url="https://api.deepseek.com")
    cmd_raw = " "
    current_time = "2025-7-8 17:20"
    if len(sys.argv)>=2:
        cmd_raw = sys.argv[1]
        current_time = sys.argv[2]
    response = client.chat.completions.create(
        model="deepseek-chat",
        messages=[
            {"role": "system", "content": "你是一个有用的助手，现在专为一个日程管理应用服务。你的工作很简单：当用户告诉你一项日程安排时，你需要自行分析出"
            "这项任务的关键参数以帮助程序构造task对象。你要给出的具体形式为（注意你的输出应该只包括这个具体形式）：task_content,start_time(YY-MM-DD HH:MM),end_time(Y-MM-DD HH:MM"
            "),priorty,class"
            "其中，优先级和类别的默认值为0，开始时间是当前的时间："+current_time},
            {"role": "user", "content": cmd_raw},
        ],
        stream=False
    )

    cmd = response.choices[0].message.content

    with open("./cmd_parsed.txt", "w") as myfile:
        myfile.write(cmd)



    print(cmd)
