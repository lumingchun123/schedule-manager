我目前设计的Users.txt存储方式：
姓名	口令hash值
Alice	123456
Bob	234567
...
我目前设计的userx_tasks.txt存储方式：
Id（可以是一个哈希值，或者按顺序分配0123）, name, start_time, reminder_time, priority(这两个枚举类型存成整数), category
E.g.:
0,go running,YYYY-MM-DD HH:MM,YYYY-MM-DD HH:MM,0,0