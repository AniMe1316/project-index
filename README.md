# 课程设计源码

阮彦溥，广州大学网络工程专业。这里是四门课程设计的源程序和设计表格，按课程分目录存放，和四份课程设计报告配套使用。

## 目录

- `01-banker-deadlock`：操作系统课程设计，银行家算法与死锁检测模拟器
- `02-model-machine-microprogram`：计算机组成与系统结构课程设计，16 条指令模型机的微指令表与指令编码表
- `03-score-management`：数据结构课程设计，学生成绩管理系统
- `04-student-registry`：程序设计课程设计，学生学籍管理系统

## 编译

三个 C++ 程序都按 C++11 写，可以直接编译：

```
g++ -std=c++11 01-banker-deadlock/src/main.cpp -o banker_deadlock
g++ -std=c++11 03-score-management/src/main.cpp -o score_management
g++ -std=c++11 04-student-registry/src/main.cpp -o student_registry
```

也可以用 CMake：

```
cmake -S . -B build
cmake --build build
```

运行后按屏幕菜单输入。`student_registry` 会在当前目录读写 `students.dat`。

## 02 目录里的表格

`docs/microinstruction_table.csv` 是 46 行 × 30 列的微指令表，用 Excel 打开即可；`docs/isa_encoding.txt` 是 16 条指令的助记符、指令码和长度对照。实验指导书提供的 `check_1.asm`、`check_2.asm` 检测程序没有收进来，运行截图留在课程设计报告里。
