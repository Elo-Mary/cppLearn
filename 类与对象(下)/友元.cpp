//友元提供了一种突破类访问限定符封装的方式，友元分为：友元函数和友元类，在函数声明或者类声明的前面加friend，并且把友元声明放到一个类的里面。
//外部友元函数可访问类的私有和保护成员，友元函数仅仅是一种声明，它不是类的成员函数。
//友元函数可以在类定义的任何地方声明，不受类访问限定符限制。
//一个函数可以是多个类的友元函数。
//友元类中的成员函数都可以是另一个类的友元函数，都可以访问另一个类中的私有和保护成员。
//友元类的关系是单向的，不具有交换性，比如A类是B类的友元，但是B类不是A类的友元。
//友元类关系不能传递，如果A是B的友元，B是C的友元，但是A不是C的友元。
//有时提供了便利。但是友元会增加耦合度，破坏了封装，所以友元不宜多用。


//代码参考 类与对象(中)练习

#include<iostream>
using namespace std;

//友元函数
// 前置声明，否则A中的友元函数声明编译器不认识B
class B;
class A
{
	// 友元声明
	friend void func(const A& aa, const B& bb);
private:
	int _a1 = 1;
	int _a2 = 2;
};
class B
{
	// 友元声明
	friend void func(const A& aa, const B& bb);
private:
	int _b1 = 3;
	int _b2 = 4;
};
void func(const A& aa, const B& bb)
{
	cout << aa._a1 << endl;
	cout << bb._b1 << endl;
}





//友元类
class A
{
	// 友元声明
	friend class B;
private:
	int _a1 = 1;
	int _a2 = 2;
};
class B
{
public:
	void func1(const A& aa)
	{
		cout << aa._a1 << endl;
		cout << _b1 << endl;
	}
	void func2(const A& aa)
	{
		cout << aa._a2 << endl;
		cout << _b2 << endl;
	}
private:
	int _b1 = 3;
	int _b2 = 4;
};