# 银行家算法与死锁检测模拟器

操作系统课程设计，源程序在 `src/main.cpp`。

程序有两个模式：银行家算法在分配前检查请求是否安全并输出安全序列；死锁检测找出死锁进程，按撤销优先级数值最低的进程回收资源，重复检测直到恢复。支持 1~20 个进程、1~10 类资源。

数据结构用 `struct Process` 保存 pid、priority 和 Allocation、Max、Need 三个向量，全局维护 `Available`。`isSafe()` 用 work 向量模拟进程执行与资源回收；死锁检测沿用同一套判断，未能完成的进程即死锁集合。

调试时改过几处输入问题：原先输入非法 PID 会触发 vector 下标越界，资源向量少输数字会错位，Allocation 大于 Max 会让 Need 为负，总分配量超过总资源会让 Available 为负。现在通过 `readInt()`、`readVector()` 统一读入并恢复 cin 流，录入时校验 Allocation ≤ Max 和全局分配总量，请求 PID 限定在 0 到 procNum - 1 之间。用原先把程序弄崩的几组输入重跑，都能给出提示并返回菜单。

编译：

```
g++ -std=c++11 src/main.cpp -o banker_deadlock
```
