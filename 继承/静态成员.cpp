#include<iostream>
#include<algorithm>
#include<string>
#include<vector>
using namespace std;

class Person
{
public:
	string _name;
	static int _count;
};

int Person::_count = 0;

class Student : public Person
{
protected:
	int _stuNum;
};

//int main()
//{
//	Person p;
//	Student s;
//	
//	cout << &p._name << endl;
//	cout << &s._name << endl;
//	// 这里的运行结果可以看到非静态成员_name的地址是不一样的
//	// 说明派生类继承下来了，父类派生类对象各有一份
//	
//	cout << &p._count << endl;
//	cout << &s._count << endl;
//	// 这里的运行结果可以看到静态成员_count的地址是一样的
//	// 说明派生类和基类共用同一份静态成员
//
//	cout << Person::_count << endl;
//	cout << Student::_count << endl;
//	// 公有的情况下，父类派生类指定类域都可以访问静态成员
//
//	return 0;
//}
