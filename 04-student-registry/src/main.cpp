#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <limits>
using namespace std;
// 学生类，存储学生基本信息
class Student
{
private:
string id; // 学号
string name; // 姓名
string gender; // 性别
int age; // 年龄
string classNum; // 班号
string major; // 专业名称
string department; // 系别
public:
Student() : age(0) {}
Student(string id, string name, string gender, int age,
string classNum, string major, string department)
: id(id), name(name), gender(gender), age(age),
classNum(classNum), major(major), department(department) {}
string getId() const { return id; }
string getName() const { return name; }
string getGender() const { return gender; }
int getAge() const { return age; }
string getClassNum() const { return classNum; }
string getMajor() const { return major; }
string getDepartment() const { return department; }
void setId(string id) { this->id = id; }
void setName(string name) { this->name = name; }
void setGender(string gender) { this->gender = gender; }
void setAge(int age) { this->age = age; }
void setClassNum(string classNum) { this->classNum = classNum; }
void setMajor(string major) { this->major = major; }
void setDepartment(string department) { this->department = department; }
// 将学生信息转换为字符串，用于文件存储
string toString() const
{
return id + "," + name + "," + gender + "," + to_string(age) + "," +
classNum + "," + major + "," + department;
}
// 从字符串解析学生信息，用于从文件加载
void fromString(const string& str)
{
size_t pos = 0, prev = 0;
vector<string> tokens;

while ((pos = str.find(',', prev)) != string::npos)
{
tokens.push_back(str.substr(prev, pos - prev));
prev = pos + 1;
}
tokens.push_back(str.substr(prev));

if (tokens.size() == 7)
{
id = tokens[0];
name = tokens[1];
gender = tokens[2];
try { age = stoi(tokens[3]); } catch (...) { age = 0; return; }
classNum = tokens[4];
major = tokens[5];
department = tokens[6];
}
}
// 显示学生信息
void display() const
{
cout << left << setw(10) << id << setw(10) << name << setw(8) << gender
<< setw(8) << age << setw(12) << classNum << setw(20) << major
<< setw(20) << department << endl;
}
};
// 学生管理类，实现对学生信息的各种操作
class StudentManager
{
private:
vector<Student> students;
string filename;

// 查找学生索引
int findStudentIndexById(const string& id)
{
for (size_t i = 0; i < students.size(); i++)
{
if (students[i].getId() == id)
{
return i;
}
}
return -1;
}

int findStudentIndexByName(const string& name)
{
for (size_t i = 0; i < students.size(); i++)
{
if (students[i].getName() == name)
{
return i;
}
}
return -1;
}

public:
StudentManager(const string& file = "students.dat") : filename(file)
{
loadFromFile();
}


// 录入学生信息
void addStudent()
{
string id, name, gender, classNum, major, department;
int age;

cout << "请输入学号: ";
cin >> id;

// 检查学号是否已存在
if (findStudentIndexById(id) != -1)
{
cout << "该学号已存在！" << endl;
return;
}

cout << "请输入姓名: ";
cin.ignore(numeric_limits<streamsize>::max(), '\n'); getline(cin, name);
cout << "请输入性别(男/女): ";
if (!(cin >> gender) || (gender != "男" && gender != "女")) { cout << "性别输入非法（请输入男/女）！" << endl; return; }
cout << "请输入年龄: ";
if (!(cin >> age) || age < 1 || age > 120) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "年龄输入非法（应为 1~120）！" << endl; return; }
cout << "请输入班号: ";
cin.ignore(numeric_limits<streamsize>::max(), '\n'); getline(cin, classNum);
cout << "请输入专业名称: ";
cin.ignore(numeric_limits<streamsize>::max(), '\n');
getline(cin, major);
cout << "请输入系别: ";
getline(cin, department);

Student student(id, name, gender, age, classNum, major, department);
        if (student.getAge() <= 0) continue;
if (findStudentIndexById(student.getId()) == -1) students.push_back(student);
cout << "学生信息添加成功！" << endl;
}

// 删除学生信息
void deleteStudent()
{
string id;
cout << "请输入要删除的学生学号: ";
cin >> id;

int index = findStudentIndexById(id);
if (index == -1)
{
cout << "未找到该学号的学生！" << endl;
return;
}

students.erase(students.begin() + index);
cout << "学生信息删除成功！" << endl;
}

// 修改学生信息
void modifyStudent()
{
string id;
cout << "请输入要修改的学生学号: ";
cin >> id;

int index = findStudentIndexById(id);
if (index == -1)
{
cout << "未找到该学号的学生！" << endl;
return;
}

cout << "当前学生信息：" << endl;
students[index].display();

string name, gender, classNum, major, department;
int age;

cout << "请输入新的姓名(不修改请按回车): ";
cin >> name;
if (!name.empty())
{
students[index].setName(name);
}

cout << "请输入新的性别(男/女)(不修改请按回车): ";
getline(cin, gender);
        if (!gender.empty() && gender != "男" && gender != "女") { cout << "性别输入非法（请输入男/女）！" << endl; return; }
if (!gender.empty())
{
students[index].setGender(gender);
}

cout << "请输入新的年龄(不修改请输入-1): ";
if (!(cin >> age) || (age != -1 && (age < 1 || age > 120))) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "年龄输入非法（应为 -1 或 1~120）！" << endl; return; }
if (age != -1)
{
students[index].setAge(age);
}

cout << "请输入新的班号(不修改请按回车): ";
cin >> classNum;
if (!classNum.empty())
{
students[index].setClassNum(classNum);
}

cout << "请输入新的专业名称(不修改请按回车): ";
cin.ignore();
getline(cin, major);
if (!major.empty())
{
students[index].setMajor(major);
}

cout << "请输入新的系别(不修改请按回车): ";
getline(cin, department);
if (!department.empty())
{
students[index].setDepartment(department);
}

cout << "学生信息修改成功！" << endl;
}

// 按学号查询学生
void queryStudentById()
{
string id;
cout << "请输入要查询的学生学号: ";
cin >> id;

int index = findStudentIndexById(id);
if (index == -1)
{
cout << "未找到该学号的学生！" << endl;
return;
}

cout << "查询结果：" << endl;
students[index].display();
}

// 按姓名查询学生
void queryStudentByName()
{
string name;
cout << "请输入要查询的学生姓名: ";
cin >> name;

int index = findStudentIndexByName(name);
if (index == -1)
{
cout << "未找到该姓名的学生！" << endl;
return;
}

cout << "查询结果：" << endl;
students[index].display();
}

// 按性别查询学生
void queryStudentByGender()
{
string gender;
cout << "请输入要查询的性别(男/女): ";
cin >> gender;

bool found = false;
cout << "查询结果：" << endl;
cout << left << setw(10) << "学号" << setw(10) << "姓名" << setw(8) << "性别"
<< setw(8) << "年龄" << setw(12) << "班号" << setw(20) << "专业"
<< setw(20) << "系别" << endl;

for (const auto& student : students)
{
if (student.getGender() == gender)
{
student.display();
found = true;
}
}

if (!found) {
cout << "未找到该性别的学生！" << endl;
}
}

// 按班号查询学生
void queryStudentByClass()
{
string classNum;
cout << "请输入要查询的班号: ";
cin >> classNum;

bool found = false;
cout << "查询结果：" << endl;
cout << left << setw(10) << "学号" << setw(10) << "姓名" << setw(8) << "性别"
<< setw(8) << "年龄" << setw(12) << "班号" << setw(20) << "专业"
<< setw(20) << "系别" << endl;

for (const auto& student : students)
{
if (student.getClassNum() == classNum)
{
student.display();
found = true;
}
}

if (!found)
{
cout << "未找到该班号的学生！" << endl;
}
}

// 按性别统计学生人数
void ByGender()
{
int maleCount = 0, femaleCount = 0;

for (const auto& student : students)
{
if (student.getGender() == "男")
{
maleCount++;
}
else if (student.getGender() == "女")
{
femaleCount++;
}
}

cout << "性别统计结果：" << endl;
cout << "男生人数: " << maleCount << endl;
cout << "女生人数: " << femaleCount << endl;
}

// 按班号统计学生人数
void ByClass()
{
if (students.empty())
{
cout << "没有学生数据！" << endl;
return;
}

vector<string> classNums;
// 获取所有不同的班号
for (const auto& student : students)
{
if (find(classNums.begin(), classNums.end(), student.getClassNum()) == classNums.end())
{
classNums.push_back(student.getClassNum());
}
}

cout << "班号统计结果：" << endl;
for (const auto& classNum : classNums)
{
int count = 0;
for (const auto& student : students)
{
if (student.getClassNum() == classNum)
{
count++;
}
}
cout << "班号 " << classNum << " 人数: " << count << endl;
}
}

// 按年龄统计学生人数
void ByAge()
{
if (students.empty())
{
cout << "没有学生数据！" << endl;
return;
}

vector<int> ages;
// 获取所有不同的年龄
for (const auto& student : students)
{
if (find(ages.begin(), ages.end(), student.getAge()) == ages.end())
{
ages.push_back(student.getAge());
}
}

cout << "年龄统计结果：" << endl;
for (int age : ages)
{
int count = 0;
for (const auto& student : students)
{
if (student.getAge() == age)
{
count++;
}
}
cout << "年龄 " << age << " 人数: " << count << endl;
}
}

// 按系别统计学生人数
void ByDepartment()
{
if (students.empty())
{
cout << "没有学生数据！" << endl;
return;
}

vector<string> departments;
// 获取所有不同的系别
for (const auto& student : students)
{
if (find(departments.begin(), departments.end(), student.getDepartment()) == departments.end())
{
departments.push_back(student.getDepartment());
}
}

cout << "系别统计结果：" << endl;
for (const auto& dept : departments)
{
int count = 0;
for (const auto& student : students)
{
if (student.getDepartment() == dept)
{
count++;
}
}
cout << "系别 " << dept << " 人数: " << count << endl;
}
}

// 显示所有学生信息
void displayAllStudents()
{
if (students.empty())
{
cout << "没有学生数据！" << endl;
return;
}

cout << "所有学生信息：" << endl;
cout << left << setw(10) << "学号" << setw(10) << "姓名" << setw(8) << "性别"
<< setw(8) << "年龄" << setw(12) << "班号" << setw(20) << "专业"
<< setw(20) << "系别" << endl;

for (const auto& student : students)
{
student.display();
}
}

// 保存数据到文件
void saveToFile()
{
ofstream outFile(filename);
if (!outFile)
{
cout << "无法打开文件进行写入！" << endl;
return;
}

for (const auto& student : students)
{
outFile << student.toString() << endl;
}

outFile.close();
cout << "数据已保存到文件 " << filename << endl;
}

// 从文件加载数据
void loadFromFile()
{
ifstream inFile(filename);
if (!inFile)
{
cout << "未找到数据文件，将创建新文件。" << endl;
return;
}

string line;
students.clear();

while (getline(inFile, line))
{
if (!line.empty())
{
Student student;
student.fromString(line);
students.push_back(student);
}
}

inFile.close();
cout << "已从文件 " << filename << " 加载 " << students.size() << " 条学生记录" << endl;
}
};

// 显示主菜单
void showMainMenu()
{
cout << "\n========= 学生学籍管理系统 =========" << endl;
cout << "1. 学生基本信息录入" << endl;
cout << "2. 学生基本信息删除" << endl;
cout << "3. 学生基本信息修改" << endl;
cout << "4. 学生基本信息查询" << endl;
cout << "5. 学生基本信息统计" << endl;
cout << "6. 显示所有学生信息" << endl;
cout << "7. 保存学生信息到文件" << endl;
cout << "0. 退出系统" << endl;
cout << "请选择操作(0-7): ";
}

// 显示查询菜单
void showQueryMenu()
{
cout << "\n========= 查询菜单 =========" << endl;
cout << "1. 按学号查询单个学生信息" << endl;
cout << "2. 按姓名查询单个学生信息" << endl;
cout << "3. 按性别查询学生信息" << endl;
cout << "4. 按班号查询学生信息" << endl;
cout << "0. 返回主菜单" << endl;
cout << "请选择操作(0-4): ";
}

// 显示统计菜单
void showStatMenu()
{
cout << "\n========= 统计菜单 =========" << endl;
cout << "1. 按性别统计学生人数" << endl;
cout << "2. 按班号统计学生人数" << endl;
cout << "3. 按年龄统计学生人数" << endl;
cout << "4. 按系别统计学生人数" << endl;
cout << "0. 返回主菜单" << endl;
cout << "请选择操作(0-4): ";
}

int main()
{
StudentManager manager;
int choice, subChoice;

while (true)
{
showMainMenu();
if (!(cin >> choice)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
cin.ignore(numeric_limits<streamsize>::max(), '\n');

switch (choice)
{
case 0: // 退出系统
cout << "感谢使用学生学籍管理系统，再见！" << endl;
return 0;

case 1: // 学生信息录入
manager.addStudent();
break;

case 2: // 学生信息删除
manager.deleteStudent();
break;

case 3: // 学生信息修改
manager.modifyStudent();
break;

case 4: { // 学生信息查询
while (true)
{
showQueryMenu();
cin >> subChoice;
cin.ignore();

switch (subChoice)
{
case 0: goto mainMenu; // 返回主菜单
case 1: manager.queryStudentById(); break;
case 2: manager.queryStudentByName(); break;
case 3: manager.queryStudentByGender(); break;
case 4: manager.queryStudentByClass(); break;
default: cout << "无效选择，请重新输入！" << endl;
}
}
}

case 5: { // 学生信息统计
while (true)
{
showStatMenu();
cin >> subChoice;
cin.ignore();

switch (subChoice)
{
case 0: goto mainMenu; // 返回主菜单
case 1: manager.ByGender(); break;
case 2: manager.ByClass(); break;
case 3: manager.ByAge(); break;
case 4: manager.ByDepartment(); break;
default: cout << "无效选择，请重新输入！" << endl;
}
}
}

case 6: // 显示所有学生信息
manager.displayAllStudents();
break;

case 7: // 保存学生信息到文件
manager.saveToFile();
break;

default:
cout << "无效选择，请重新输入！" << endl;
}

mainMenu:; // 标签用于跳出嵌套循环
cout << "\n按Enter键继续...";
cin.get(); // 等待用户确认
}

return 0;
}
