#include<iostream>
using namespace std;


// 下面编译为32位程序的运行结果是什么（）
// A.编译报错   B.运行报错   C.8   D.12
//class Base
//{
//public:
//	virtual void Func1()
//	{
//		cout << "Func1()" << endl;
//	}
//protected:
//	int _b = 1;
//	char _ch = 'x';
//};
//int main()
//{
//	Base b;
//	cout << sizeof(b) << endl;
//	return 0;
//}

// 答案是d
// 使用监视窗口可以看到，除了int和char，还有一个指针放在最前面(前后都有可能，取决于平台)
// 虚函数表指针
// 这个指针指向一个表，这个表里面保存了所有虚函数的地址，
// 名为：虚函数表，简称虚表，本质是函数指针数组

//class Person {
//public:
//	virtual void BuyTicket() { cout << "买票-全价" << endl; }
//private:
//	string _name;
//};
//class Student : public Person {
//public:
//	virtual void BuyTicket() { cout << "买票-打折" << endl; }
//private:
//	string _id;
//};
//class Soldier : public Person {
//public:
//	virtual void BuyTicket() { cout << "买票-优先" << endl; }
//private:
//	string _codename;
//};
//void Func(Person* ptr)
//{
//	// 这里可以看到虽然都是Person指针Ptr在调用BuyTicket
//	// 但是跟ptr没关系，而是由ptr指向的对象决定的。
//	ptr->BuyTicket();
//}
//int main()
//{
//	// 其次多态不仅仅发生在派生类对象之间，多个派生类继承基类，重写虚函数后
//	// 多态也会发生在多个派生类之间。
//	Person ps;
//	Student st;
//	Soldier sr;
//	Func(&ps);
//	Func(&st);
//	Func(&sr);
//	return 0;
//}
// 满足多态：
// 运行时到指向对象虚函数表中找到对应虚函数调用
// 不满足多态：
// 编译链接时就确定函数地址





/*
虚函数表
基类对象的虚函数表中存放基类所有虚函数的地址。同类型的对象共用同一张虚表, 不同类型的对
象各自有独立的虚表, 所以基类和派生类有各自独立的虚表。

派生类由两部分构成, 继承下来的基类和自己的成员, 一般情况下, 继承下来的基类中有虚函数表
指针, 自己就不会再生成虚函数表指针。但是要注意的这里继承下来的基类部分虚函数表指针和基
类对象的虚函数表指针不是同一个, 就像基类对象的成员和派生类对象中的基类对象成员也独立
的。

派生类中重写的基类的虚函数, 派生类的虚函数表中对应的虚函数就会被覆盖成派生类重写的虚函
数地址。

派生类的虚函数表中包含, (1)基类的虚函数地址, (2)派生类重写的虚函数地址完成覆盖, (3)派生类
自己的虚函数地址三个部分。

虚函数表本质是一个存虚函数指针的指针数组, 一般情况这个数组最后面放了一个0x00000000标
记。(这个C++并没有进行规定, 各个编译器自行定义的, vs系列编译器会再后面放个0x00000000
标记, g++系列编译不会放)

虚函数存在哪的 ? 虚函数和普通函数一样的, 编译好后是一段指令, 都是存在代码段的, 只是虚函
数的地址又存到了虚表中。
*/

// 虚函数表存在哪的 ? 这个问题严格说并没有标准答案C++标准并没有规定, 我们写下面的代码可以
// 对比验证一下。vs下是存在代码段(常量区)

class Base {
public:
	virtual void func1() { cout << "Base::func1" << endl; }
	virtual void func2() { cout << "Base::func2" << endl; }
	void func5() { cout << "Base::func5" << endl; }
protected:
	int a = 1;
};
class Derive : public Base
{
public:
	// 重写基类的func1
	virtual void func1() { cout << "Derive::func1" << endl; }
	virtual void func3() { cout << "Derive::func1" << endl; }
	void func4() { cout << "Derive::func4" << endl; }
protected:
	int b = 2;
};

int main()
{
	int i = 0;
	static int j = 1;
	int* p1 = new int;
	const char* p2 = "xxxxxxxx";
	printf("栈:%p\n", &i);
	printf("静态区:%p\n", &j);
	printf("堆:%p\n", p1);
	printf("常量区:%p\n", p2);
	Base b;
	Derive d;
	Base* p3 = &b;
	Derive* p4 = &d;
	printf("Person虚表地址:%p\n", *(int*)p3);
	printf("Student虚表地址:%p\n", *(int*)p4);
	printf("虚函数地址:%p\n", &Base::func1);
	printf("普通函数地址:%p\n", &Base::func5);
	return 0;
}
