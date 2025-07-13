# Please install OpenAI SDK first: `pip3 install openai`
# -*- coding: utf-8 -*-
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
            "这项任务的关键参数以帮助程序构造task对象。你要给出的具体形式为（注意你的输出应该只包括这个具体形式）：任务内容,开始时间,提前提醒时间"
            ",优先级,任务类别"
            "，任务内容、开始/提醒时间、优先级、类别需要你根据用户的话自行判断，但不要留空或不给,回复的方式是直接用你觉得合适的内容去**替换**那个形式里的关键词,不需要再把关键词给一遍。如果不能有效识别任务内容，任务内容项就用任务二字代替，但这只能在确实无法识别的情况下使用。如果用户输入有有效内容，那么你要先合理推测和联想。注意，那两个时间项要求你"
            "用以下格式给出：YY-MM-DD HH:MM。其中，优先级默认值为1，类别的默认值为4，他们两个是整数，默认的开始时间是当前的时间："+current_time+",但还是要智能地决定开始时间和提前提醒时间，提前提醒时间默认提前一个小时，除非用户特别指定。如果可以，尽量不要把类别和优先级设置为默认，利用联想找到一个最合适的类别和优先级。其中低优先级对应输出0，中优先级对应输出1，高优先级对应输出2。类别工作对应0，个人事务对应1，学习对应2，健康对应3，其他对应4."
            ",再重复一遍，任务的形式为：任务内容,开始时间,结束时间,优先级,任务类别"},
            {"role": "user", "content": cmd_raw},
        ],
        stream=False
    )

    cmd = response.choices[0].message.content

    with open("./data/cmd_parsed.txt", "w") as myfile:
        myfile.write(cmd)



    print(cmd)

