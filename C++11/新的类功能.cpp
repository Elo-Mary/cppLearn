#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
#include <algorithm>
#include "mystring.h"
using namespace std;

// 默认的移动构造和移动赋值

/*
如果你没有自己实现移动构造函数，且没有实现析构函数 、拷贝构造、拷贝赋值重载中的任意一
个。那么编译器会自动生成一个默认移动构造。默认生成的移动构造函数，对于内置类型成员会执
行逐成员按字节拷贝，自定义类型成员，则需要看这个成员是否实现移动构造，如果实现了就调用
移动构造，没有实现就调用拷贝构造。

如果你没有自己实现移动赋值重载函数，且没有实现析构函数 、拷贝构造、拷贝赋值重载中的任意
一个，那么编译器会自动生成一个默认移动赋值。默认生成的移动构造函数，对于内置类型成员会
执行逐成员按字节拷贝，自定义类型成员，则需要看这个成员是否实现移动赋值，如果实现了就调
用移动赋值，没有实现就调用拷贝赋值。(默认移动赋值跟上面移动构造完全类似)
*/


/*
C++11可以让你更好的控制要使用的默认函数。假设你要使用某个默认的函数，但是因为一些原因
这个函数没有默认生成。比如: 我们提供了拷贝构造，就不会生成移动构造了，那么我们可以使用
default关键字显示指定移动构造生成。

如果能想要限制某些默认函数的生成，在C++98中，是该函数设置成private，并且只声明补丁已，
这样只要其他人想要调用就会报错。在C++11中更简单，只需在该函数声明加上=delete即可，该语
法指示编译器不生成对应函数的默认版本，称=delete修饰的函数为删除函数。
*/

class Person final
{
public:
	Person(const char* name = "", int age = 0)
		:_name(name)
		, _age(age)
	{
	}

	Person(const Person& p) = default;
	Person(Person&& p) = default;
	Person& operator=(const Person& p) = default;
	Person& operator=(Person&& p) = default;

	//Person(const Person& p) = delete;

private:
	my::string _name;
	int _age = 0;
};

void test41()
{
	Person s1;
	Person s2 = s1;
	Person s3 = std::move(s1);	//默认移动构造
	Person s4;
	s4 = std::move(s2);		//默认移动赋值
}



/*
委托构造函数

C++中的委托构造函数允许一个构造函数调用同类中的其它构造函数，从而减少代码重复
并提高可维护性

被委托的构造函数必须初始化所有成员变量，因为委托构造函数后不能再重复初始化
*/

class example
{
public:
	example(int a, int b)
		:_x(a)
		, _y(b)
	{
		cout << "目标构造函数\n";
	}

	example(int a)
		:example(a, 0)
		//,_y(1)	//委托构造只能全部交给目标构造函数，不能自己再次初始化
	{
		cout << "委托构造函数\n";
	}

private:
	int _x;
	int _y;
};

void test42()
{
	example e1(1, 2);
	example e2(1);
}



/*
继承构造函数
允许派生类直接继承基类的构造函数，而不需要手动重新定义它们
这一特性显著简化了派生类的编写，特别是在基类有多个构造函数的情况下

派生类继承基类的普通构造函数，特殊的拷贝构造函数/移动构造函数不继承

继承构造函数中派生类自己的成员变量如果有缺省值会使用缺省值初始化，
如果没有缺省值那么和之前类似，内置类型成员不确定，自定义类型成员使用默认构造函数
*/

// 只适合两类类
// 1.没有成员变量的派生类
// 2.成员变量都有缺省值，并且想用缺省值进行初始化

class Base {
public:
	Base(int x, double d)
		:_x(x)
		, _d(d)
	{
	}
	Base(int x)
		:_x(x)
	{
	}
	Base(double d)
		:_d(d)
	{
	}
protected:
	int _x = 0;
	double _d = 0;
};

//传统写法
class Derived1 :public Base
{
public:
	Derived1(int x) : Base(x) {}
	Derived1(double d) : Base(d) {}
	Derived1(int x, double d) : Base(x, d) {}
};
//C++11继承基类所有构造函数
class Derived2 :public Base
{
public:
	using Base::Base;
};

void test43()
{
	Derived2 d(1, 2);
}

//int main()
//{
//	test43();
//	return 0;
//}