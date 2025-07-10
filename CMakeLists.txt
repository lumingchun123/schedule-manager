# 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(Myproject)

# C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(main main.cpp command.cpp task_manager.cpp task.cpp user.cpp crypto.cpp reminder.cpp)

target_link_libraries(main pthread)
