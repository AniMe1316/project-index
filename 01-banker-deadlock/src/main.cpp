#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <climits>
#include <limits>
using namespace std;
const int MAX_PROC = 20;
const int MAX_RES = 10;
struct Process  // 进程结构体
{   
    int pid;
    int priority;    // 优先级，数字越小优先级越低
    vector<int> Allocation; // 已分配资源
    vector<int> Max;        // 最大需求资源
    vector<int> Need;       // 剩余需求 Need = Max - Allocation
    Process() {}
    Process(int p, int prio, int resCnt) 
    {
        pid = p;
        priority = prio;
        Allocation.resize(resCnt, 0);
        Max.resize(resCnt, 0);
        Need.resize(resCnt, 0);
    }
};
vector<Process> procs;    // 所有进程
vector<int> Available;    // 系统剩余资源
int procNum, resNum;      // 进程数、资源种类数
// 打印矩阵工具函数
void printMatrix(string name, vector<vector<int>> mat)  // 打印矩阵工具函数
{
    cout << "\n==== " << name << " ====\n";
    cout << setw(8) << "PID";
    for (int r = 0; r < resNum; r++) cout << setw(6) << "R" << r + 1;
    cout << endl;
    for (int i = 0; i < mat.size(); i++)
    {
        cout << setw(8) << "P" << i;
        for (int val : mat[i]) cout << setw(6) << val;
        cout << endl;
    }
}
void printAvailable() 
{
    cout << "\n==== 剩余资源 Available ====\n";
    for (int r = 0; r < resNum; r++) 
    {
        cout << "R" << r + 1 << ":" << Available[r] << "  ";
    }
    cout << endl;
}
bool isSafe(vector<Process> pList, vector<int> avail, vector<int>& safeSeq)  // 安全性算法：返回是否安全，安全序列存入safeSeq
{
    vector<bool> finish(pList.size(), false);
    vector<int> work = avail;
    int cnt = 0;
    safeSeq.clear();
    while (cnt < pList.size())
    {
        bool find = false;
        for (int i = 0; i < pList.size(); i++)
        {
            if (!finish[i])
            {
                bool canAlloc = true;
                for (int r = 0; r < resNum; r++)
                {
                    if (pList[i].Need[r] > work[r]) 
                    {
                        canAlloc = false;
                        break;
                    }
                }
                if (canAlloc) // 分配资源，进程完成释放
                {
                    for (int r = 0; r < resNum; r++)
                        work[r] += pList[i].Allocation[r];
                    finish[i] = true;
                    safeSeq.push_back(i);
                    cnt++;
                    find = true;
                }
            }
        }
        if (!find) break;
    }
    return cnt == pList.size();
}
// ===== 输入校验工具：拦截非法输入，避免 vector 下标越界与负数资源 =====
bool readInt(const string& prompt, int& val, int low, int high)
{
    while (true)
    {
        cout << prompt;
        if (cin >> val && val >= low && val <= high) return true;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "输入非法，请输入 " << low << " ~ " << high << " 之间的整数！\n";
    }
}
bool readVector(const string& prompt, vector<int>& vec, int cnt)
{
    cout << prompt << "（需输入 " << cnt << " 个非负整数）：";
    for (int i = 0; i < cnt; i++)
    {
        int v;
        if (!(cin >> v) || v < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入非法，请重新输入全部 " << cnt << " 个非负整数！\n";
            return false;
        }
        vec[i] = v;
    }
    return true;
}

void bankerMode() // 银行家算法 死锁避免
{
    cout << "\n========= 【模式1：银行家算法 - 死锁避免】 =========\n";
if (!readInt("请输入进程数量：", procNum, 1, MAX_PROC)) return;
if (!readInt("请输入资源种类数量：", resNum, 1, MAX_RES)) return;
    vector<int> totalRes(resNum);   // 输入总资源，计算Available
if (!readVector("依次输入各类资源总数量(R1 R2 ...)", totalRes, resNum)) return;
    procs.clear();//初始化
    for (int i = 0; i < procNum; i++) 
    {
        int prio;
        cout << "\n输入进程P" << i << " 优先级(数字越小优先级越低)：";
if (!(cin >> prio) || prio < 0) { cout << "优先级非法！\n"; return; }
        Process p(i, prio, resNum);
if (!readVector("输入P" + to_string(i) + "最大需求Max(R1 R2 ...)", p.Max, resNum)) return;
if (!readVector("输入P" + to_string(i) + "已分配Allocation(R1 R2 ...)", p.Allocation, resNum)) return;
        // 计算Need
        for (int r = 0; r < resNum; r++) p.Need[r] = p.Max[r] - p.Allocation[r];
        // 校验 Allocation <= Max，防止 Need 出现负数
        bool inputValid = true;
        for (int r = 0; r < resNum; r++)
            if (p.Allocation[r] > p.Max[r]) inputValid = false;
        if (!inputValid) { cout << "输入非法：已分配资源不能大于最大需求！\n"; return; }
        procs.push_back(p);
    }
    Available = totalRes;    // 计算Available
    for (auto& p : procs)
        for (int r = 0; r < resNum; r++)
            Available[r] -= p.Allocation[r];
    // 校验全局已分配资源总量不超过系统总资源，防止 Available 为负
    for (int r = 0; r < resNum; r++)
        if (Available[r] < 0) { cout << "输入非法：全局已分配资源超过系统总资源！\n"; return; }

    vector<vector<int>> allocMat, maxMat, needMat;    // 打印当前矩阵
    for (auto& p : procs) 
    {
        allocMat.push_back(p.Allocation);
        maxMat.push_back(p.Max);
        needMat.push_back(p.Need);
    }
    printMatrix("已分配矩阵 Allocation", allocMat);
    printMatrix("最大需求矩阵 Max", maxMat);
    printMatrix("需求矩阵 Need", needMat);
    printAvailable();
    int reqPid;    // 处理进程资源请求
    cout << "\n请输入发起资源请求的进程PID：";
if (!readInt("", reqPid, 0, procNum - 1)) return;  // PID 边界校验，杜绝下标越界
    vector<int> Request(resNum);
if (!readVector("输入请求资源Request(R1 R2 ...)", Request, resNum)) return;
    bool legal = true;    // 合法性校验：请求不超过自身最大需求
    for (int r = 0; r < resNum; r++) 
    {
        if (Request[r] > procs[reqPid].Need[r]) 
        {
            cout << "请求非法：进程请求资源超过自身最大需求！\n";
            legal = false; break;
        }
    }
    if (!legal) return;
    for (int r = 0; r < resNum; r++)     // 合法性校验：系统剩余资源足够分配
    {
        if (Request[r] > Available[r]) 
        {
            cout << "请求非法：系统剩余资源不足，暂不分配！\n";
            legal = false; break;
        }
    }
    if (!legal) return;
    vector<Process> tempProcs = procs;   // 模拟分配
    vector<int> tempAvail = Available;
    for (int r = 0; r < resNum; r++) {
        tempProcs[reqPid].Allocation[r] += Request[r];
        tempProcs[reqPid].Need[r] -= Request[r];
        tempAvail[r] -= Request[r];
    }
    // 安全检测
    vector<int> safeSeq;
    bool safe = isSafe(tempProcs, tempAvail, safeSeq);
    cout << "\n==== 分配后状态检测结果 ====\n";
    if (safe) {
        cout << "状态【安全】，可分配资源！\n安全序列：";
        for (int pid : safeSeq) cout << "P" << pid << " ";
        cout << endl;
    }
    else {
        cout << "状态【不安全】，拒绝本次资源分配！\n";
    }
}
void deadlockDetectMode() // 死锁检测 + 扩展：撤销最低优先级进程解除死锁
{
    cout << "\n========= 【模式2：死锁检测 + 死锁恢复扩展】 =========\n";
if (!readInt("请输入进程数量：", procNum, 1, MAX_PROC)) return;
if (!readInt("请输入资源种类数量：", resNum, 1, MAX_RES)) return;
    vector<int> totalRes(resNum);
if (!readVector("输入各类资源总数量(R1 R2 ...)", totalRes, resNum)) return;
    procs.clear();
    for (int i = 0; i < procNum; i++) 
    {
        int prio;
        cout << "\n输入进程P" << i << " 优先级(数字越小优先级越低)：";
if (!(cin >> prio) || prio < 0) { cout << "优先级非法！\n"; return; }
        Process p(i, prio, resNum);
if (!readVector("输入P" + to_string(i) + "已分配Allocation(R1 R2 ...)", p.Allocation, resNum)) return;
if (!readVector("输入P" + to_string(i) + "剩余需求Need(R1 R2 ...)", p.Need, resNum)) return;
        procs.push_back(p);
    }
    Available = totalRes; // 计算剩余资源
    for (auto& p : procs)
        for (int r = 0; r < resNum; r++)
            Available[r] -= p.Allocation[r];
    // 校验全局已分配资源总量不超过系统总资源
    for (int r = 0; r < resNum; r++)
        if (Available[r] < 0) { cout << "输入非法：全局已分配资源超过系统总资源！\n"; return; }

    vector<vector<int>> allocMat, needMat; // 打印矩阵
    for (auto& p : procs) 
    {
        allocMat.push_back(p.Allocation);
        needMat.push_back(p.Need);
    }
    printMatrix("已分配矩阵 Allocation", allocMat);
    printMatrix("需求矩阵 Need", needMat);
    printAvailable();
    vector<Process> currProcs = procs;
    vector<int> currAvail = Available;
    int loopCnt = 1;
    while (true) 
    {
        vector<int> safeSeq;
        bool safe = isSafe(currProcs, currAvail, safeSeq);
        if (safe) 
        {
            cout << "\n第" << loopCnt << "轮检测：系统无死锁，安全序列：";
            for (int pid : safeSeq) cout << "P" << pid << " ";
            cout << "\n死锁恢复完成！\n";
            break;
        }
        vector<int> deadPids;        // 找出死锁进程：finish=false 的进程
        vector<bool> finish(currProcs.size(), false);
        vector<int> work = currAvail;
        int cnt = 0;
        while (cnt < currProcs.size())
        {
            bool find = false;
            for (int i = 0; i < currProcs.size(); i++)
            {
                if (!finish[i]) 
                {
                    bool ok = true;
                    for (int r = 0; r < resNum; r++)
                        if (currProcs[i].Need[r] > work[r]) { ok = false; break; }
                    if (ok)
                    {
                        for (int r = 0; r < resNum; r++) work[r] += currProcs[i].Allocation[r];
                        finish[i] = true; cnt++; find = true;
                    }
                }
            }
            if (!find) break;
        }
        for (int i = 0; i < currProcs.size(); i++)
            if (!finish[i]) deadPids.push_back(i);
        cout << "\n第" << loopCnt << "轮检测：发生死锁！死锁进程：";
        for (int pid : deadPids) cout << "P" << pid << " ";
        cout << endl;
        int minPrio = INT_MAX;        //撤销最小优先级进程（数字最小）
        int killIdx = -1;
        for (int pid : deadPids)
        {
            if (currProcs[pid].priority < minPrio)
            {
                minPrio = currProcs[pid].priority;
                killIdx = pid;
            }
        }
        cout << "执行恢复策略：撤销优先级最低进程 P" << killIdx << "（优先级：" << minPrio << "）\n";
        // 释放该进程所有资源回Available
        for (int r = 0; r < resNum; r++)
            currAvail[r] += currProcs[killIdx].Allocation[r];
        // 删除该进程
        currProcs.erase(currProcs.begin() + killIdx);
        loopCnt++;
        printAvailable();
    }
}

void menu() 
{
    cout << "\n==================== 银行家算法与死锁检测模拟器 ====================\n";
    cout << "1. 死锁避免（银行家算法）\n";
    cout << "2. 死锁检测 + 撤销最低优先级进程恢复死锁\n";
    cout << "0. 退出程序\n";
    cout << "====================================================================\n";
    cout << "请输入功能选择：";
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int op;
    while (true)
    {
        menu();
if (!(cin >> op)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "输入错误，请重新选择！\n"; continue; }
        if (op == 1) bankerMode();
        else if (op == 2) deadlockDetectMode();
        else if (op == 0)
        {
            cout << "程序退出！\n";
            break;
        }
        else cout << "输入错误，请重新选择！\n";
    }
    return 0;
}
