#include<iostream>
#include<algorithm>
#include<string>
#include<vector>
using namespace std;

// 简单形象的理解：
// 父亲的朋友不一定是儿子的朋友

class Student; //前置声明

class Person
{
public:
	friend void Display(const Person& p, const Student& s);
protected:
	string _name; // 姓名
};

class Student : public Person
{
protected:
	int _stuNum; // 学号
};

void Display(const Person& p, const Student& s)
{
	cout << p._name << endl;
	//cout << s._stuNum << endl;
	// 编译报错：error C2248: “Student::_stuNum”: 无法访问 protected 成员
	// 解决方案：Display也变成Student 的友元即可
}

//int main()
//{
//	Person p;
//	Student s;
//	Display(p, s);
//
//	return 0;
//}
