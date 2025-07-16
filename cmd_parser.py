# Please install OpenAI SDK first: `pip3 install openai`
# 这个文件是一个命令解析器，用于从自然语言命令中提取任务信息。
import sys
from openai import OpenAI
if __name__ == "__main__":
    client = OpenAI(api_key="sk-c1981f39d7dd417e876d49ae0b12114a", base_url="https://api.deepseek.com")
    cmd_raw = " "
    current_time = "2025-7-16 17:20"
    if len(sys.argv)>=2:
        cmd_raw = sys.argv[1]
        current_time = sys.argv[2]
    response = client.chat.completions.create(
        model="deepseek-chat",
        messages=[
            {"role": "system", "content": "你是一个专门服务于日程管理应用的智能助手。当用户告诉你一条日程安排时，你需要自动提取并分析该任务的关键参数，以便程序构造对应的task对象。你必须按照以下格式直接输出提取结果（不要输出格式说明，只输出对应内容）："

"任务内容,开始时间,提醒时间,优先级,任务类别"


"说明："


"任务内容、开始时间、提醒时间、优先级、任务类别均由你根据用户提供的信息智能判断和填写。"

"时间格式均为“YY-MM-DD HH:MM”。"

"优先级用整数表示，范围0-2，分别对应low（0）、mid（1）、high（2），默认值为0。"

"任务类别用整数表示，范围0-4，分别对应work（0）、personal（1）、study（2）、health（3）、other（4），默认值为4。"

"开始时间默认是当前时间（变量current_time），但应根据任务语义智能调整。"

"提醒时间应结合任务特点合理推断，如无法确定则默认为任务开始时间前1小时。"

"无论什么情况下，都不允许生成0-2以外的优先级，或者0-4以外的种类"

"请严格按照以上格式和要求回复提取结果。"},
            {"role": "user", "content": cmd_raw},
        ],
        stream=False
    )

    cmd = response.choices[0].message.content

    with open("./data/cmd_parsed.txt", "w") as myfile:
        myfile.write(cmd)



    print(cmd)

