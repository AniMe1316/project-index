#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;
class Student
{
private:
    string id;     
    string name;  
    string gender;  
    int english;    
    int math;       
    int programming; 
    int dataStruct; 
    int total;       
    int rank;        

public:
    Student(string id = "", string name = "", string gender = "",
        int eng = 0, int math = 0, int prog = 0, int ds = 0) :
        id(id), name(name), gender(gender), english(eng), math(math),
        programming(prog), dataStruct(ds) 
    {
        calculateTotal(); 
        rank = 0;        
    }
    // 计算总分
    void calculateTotal() 
    {
        total = english + math + programming + dataStruct;
    }
    // 设置单科成绩
    void setScore(int eng, int math, int prog, int ds)
    {
        english = eng;
        this->math = math;
        programming = prog;
        dataStruct = ds;
        calculateTotal(); // 修改成绩后重新计算总分
    }
    void setRank(int r) { rank = r; }
    string getId() const { return id; }
    string getName() const { return name; }
    int getTotal() const { return total; }
    int getRank() const { return rank; }
    void display() const {
        cout << left << setw(10) << id
            << setw(8) << name
            << setw(6) << gender
            << setw(8) << english
            << setw(8) << math
            << setw(12) << programming
            << setw(12) << dataStruct
            << setw(8) << total
            << setw(6) << rank << endl;
    }
};
// 成绩管理系统类
// 输入校验工具：拦截非法字符与越界数值，避免输入流失效导致死循环
bool readInt(const string& prompt, int& val, int low, int high)
{
    while (true)
    {
        cout << prompt;
        if (cin >> val && val >= low && val <= high) return true;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "输入非法，请输入 " << low << " ~ " << high << " 之间的整数！" << endl;
    }
}

class ScoreSystem 
{
private:
    vector<Student> students; // 存储所有学生信息
    // 检查学号是否重复
    bool isIdDuplicate(const string& id) 
    {
        for (const auto& stu : students) 
        {
            if (stu.getId() == id) 
            {
                return true;
            }
        }
        return false;
    }
    // 检查成绩是否合法（0-100分）
    bool isScoreValid(int score) 
    {
        return score >= 0 && score <= 100;
    }
    void stableSortByTotal() 
    {
        // 插入排序实现稳定排序（降序）
for (size_t i = 1; i < students.size(); ++i)
        {
            Student key = students[i];
int j = static_cast<int>(i) - 1;
            while (j >= 0 && students[j].getTotal() < key.getTotal())
            {
                students[j + 1] = students[j];
                j--;
            }
            students[j + 1] = key;
        }
        // 处理并列名次
        setRanks();
    }
    // 计算名次（并列处理）
    void setRanks()
    {
        if (students.empty()) return;
        students[0].setRank(1);
for (size_t i = 1; i < students.size(); ++i)
        {
            if (students[i].getTotal() == students[i - 1].getTotal()) 
            {
                // 总分相同，名次相同
                students[i].setRank(students[i - 1].getRank());
            }
            else {
                // 总分不同，名次为当前位置+1
students[i].setRank(static_cast<int>(i) + 1);
            }
        }
    }

public:
    //录入学生信息
    void addStudent() 
    {
        string id, name, gender;
        int eng, math, prog, ds;
        // 输入学号并查重
        cout << "请输入学号：";
        cin >> id;
        if (isIdDuplicate(id)) 
        {
            cout << "错误：学号" << id << "已存在！" << endl;
            return;
        }
        cout << "请输入姓名：";
        cin >> name;
        cout << "请输入性别（男/女）：";
if (!(cin >> gender) || (gender != "男" && gender != "女")) { cout << "性别输入非法（请输入男/女）！" << endl; return; }
        // 输入成绩并校验
readInt("请输入英语成绩（0-100）：", eng, 0, 100)
        if (!isScoreValid(eng)) 
        {
            cout << "错误：成绩必须在0-100之间！" << endl;
            return;
        }
readInt("请输入数学成绩（0-100）：", math, 0, 100)
        if (!isScoreValid(math)) 
        {
            cout << "错误：成绩必须在0-100之间！" << endl;
            return;
        }
readInt("请输入程序设计成绩（0-100）：", prog, 0, 100)
        if (!isScoreValid(prog)) 
        {
            cout << "错误：成绩必须在0-100之间！" << endl;
            return;
        }
readInt("请输入数据结构成绩（0-100）：", ds, 0, 100)
        if (!isScoreValid(ds)) 
        {
            cout << "错误：成绩必须在0-100之间！" << endl;
            return;
        }
        students.emplace_back(id, name, gender, eng, math, prog, ds);
        cout << "学生信息录入成功！" << endl;
    }
    // 查询学生信息
    void queryStudent()
    {
        if (students.empty()) 
        {
            cout << "暂无学生信息！" << endl;
            return;
        }
        int choice;
        cout << "请选择查询方式：" << endl;
        cout << "1. 按学号查询" << endl;
        cout << "2. 按姓名查询" << endl;
if (!readInt("请输入选择：", choice, 1, 2)) return;

        if (choice == 1)
        {
            // 按学号查询
            string id;
            cout << "请输入要查询的学号：";
            cin >> id;
            bool found = false;
            cout << endl << "查询结果：" << endl;
            printHeader();
            for (const auto& stu : students) 
            {
                if (stu.getId() == id) 
                {
                    stu.display();
                    found = true;
                    break;
                }
            }
            if (!found) 
            {
                cout << "未找到学号为" << id << "的学生！" << endl;
            }
        }
        else if (choice == 2) 
        {
            // 按姓名查询
            string name;
            cout << "请输入要查询的姓名：";
            cin >> name;
            bool found = false;
            cout << endl << "查询结果：" << endl;
            printHeader();
            for (const auto& stu : students) 
            {
                if (stu.getName() == name)
                {
                    stu.display();
                    found = true;
                }
            }
            if (!found) 
            {
                cout << "未找到姓名为" << name << "的学生！" << endl;
            }
        }
        else {
            cout << "无效的选择！" << endl;
        }
    }
    // 修改学生成绩（按学号）
    void modifyStudentScore()
    {
        if (students.empty()) 
        {
            cout << "暂无学生信息！" << endl;
            return;
        }
        string id;
        cout << "请输入要修改成绩的学生学号：";
        cin >> id;
        // 查找学生
        for (auto& stu : students)
        {
            if (stu.getId() == id) 
            {
                int eng, math, prog, ds;
                cout << "当前学生信息：" << endl;
                printHeader();
                stu.display();
                // 输入新成绩并校验
readInt("请输入新的英语成绩（0-100）：", eng, 0, 100)
                if (!isScoreValid(eng)) 
                {
                    cout << "错误：成绩必须在0-100之间！" << endl;
                    return;
                }
readInt("请输入新的数学成绩（0-100）：", math, 0, 100)
                if (!isScoreValid(math)) {
                    cout << "错误：成绩必须在0-100之间！" << endl;
                    return;
                }
readInt("请输入新的程序设计成绩（0-100）：", prog, 0, 100)
                if (!isScoreValid(prog)) 
                {
                    cout << "错误：成绩必须在0-100之间！" << endl;
                    return;
                }
readInt("请输入新的数据结构成绩（0-100）：", ds, 0, 100)
                if (!isScoreValid(ds))
                {
                    cout << "错误：成绩必须在0-100之间！" << endl;
                    return;
                }
                // 修改成绩
                stu.setScore(eng, math, prog, ds);
                // 重新排序并更新名次
                stableSortByTotal();
                cout << "成绩修改成功！" << endl;
                return;
            }
        }

        cout << "未找到学号为" << id << "的学生！" << endl;
    }
    // 按总分排序（稳定排序+并列名次）
    void sortStudents() {
        if (students.empty()) {
            cout << "暂无学生信息！" << endl;
            return;
        }
        stableSortByTotal();
        cout << "排序完成！" << endl;
    }
    // 输出所有学生信息
    void printAllStudents()
    {
        if (students.empty())
        {
            cout << "暂无学生信息！" << endl;
            return;
        }
        // 确保排序和名次正确
        stableSortByTotal();
        cout << endl << "所有学生信息（按总分降序）：" << endl;
        printHeader();
        for (const auto& stu : students) 
        {
            stu.display();
        }
    }
    void printHeader()
    {
        cout << left << setw(10) << "学号"
            << setw(8) << "姓名"
            << setw(6) << "性别"
            << setw(8) << "英语"
            << setw(8) << "数学"
            << setw(12) << "程序设计"
            << setw(12) << "数据结构"
            << setw(8) << "总分"
            << setw(6) << "名次" << endl;
        cout << "------------------------------------------------------------"
            "-------------------------" << endl;
    }
    // 显示主菜单
    void showMenu()
    {
        cout << endl << " 学生成绩管理系统 " << endl;
        cout << "1. 录入学生信息" << endl;
        cout << "2. 查询学生信息" << endl;
        cout << "3. 修改学生成绩" << endl;
        cout << "4. 总分排序（稳定排序）" << endl;
        cout << "5. 输出所有学生信息" << endl;
        cout << "6. 退出系统" << endl;
        cout << "请输入功能选项（1-6）：";
    }
    // 运行系统
    void run()
    {
        int choice;
        while (true) 
        {
            showMenu();
readInt("", choice, 1, 6)
            switch (choice) 
            {
            case 1:
                addStudent();
                break;
            case 2:
                queryStudent();
                break;
            case 3:
                modifyStudentScore();
                break;
            case 4:
                sortStudents();
                break;
            case 5:
                printAllStudents();
                break;
            case 6:
                cout << "感谢使用学生成绩管理系统，再见！" << endl;
return;
            default:
                cout << "无效的选项，请重新输入！" << endl;
            }
            // 暂停以便查看结果
cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
// 清屏依赖终端平台，此处移除以保证跨平台可移植性
        }
    }
};

int main()
{
    ScoreSystem system;
    system.run();
    return 0;
}
