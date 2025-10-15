#include<iostream>
#include<string>
using namespace std;

/*
多态(polymorphism)的概念:通俗来说,就是多种形态。
多态分为编译时多态(静态多态)和运行时多态(动态多态),
这里我们重点讲运行时多态,编译时多态(静态多态)和运行时多态(动态多态)。
编译时多态(静态多态)主要就是我们前面讲的函数重载和函数模板,他们传不同类型的参数就可以调用不同的
函数,通过参数不同达到多种形态,之所以叫编译时多态,是因为他们实参传给形参的参数匹配是在
编译时完成的,我们把编译时一般归为静态,运行时归为动态。
*/

//int main()
//{
//	double d = 1.1;
//	int i = 2;
//	cout << d << " ";
//	cout << i << " ";
//	return 0;
//}


//class Person {
//public:
//	virtual void BuyTicket() { cout << "买票-全价" << endl; }
//};
//
//class Student : public Person {
//	//public:
//private:// 函数重写时依然继承了基类的壳，因此依然是public
//	virtual void BuyTicket() { cout << "买票-打折" << endl; }
//};
//
//void Func(Person& ptr)// 必须使用指针或引用，对象无法构成多态
//{
//	// 这里可以看到虽然都是Person指针Ptr在调用BuyTicket
//	// 但是跟ptr没关系，而是由ptr指向的对象决定的。
//	ptr.BuyTicket();
//}

//int main()
//{
//	Person ps;
//	Student st;
//	Func(ps);
//	Func(st);
//	return 0;
//}


// 以下程序两次输出结果分别是什么（）
// A:A->0   B:B->1   C:A->1   D:B->0   E:编译出错   F:以上都不正确
//class A
//{
//public:
//	virtual void func(int val = 1) { std::cout << "A->" << val << std::endl; }
//	virtual void test() { func(); }
//};
//class B : public A
//{
//public:
//	void func(int val = 0) { std::cout << "B->" << val << std::endl; }
//};
//int main(int argc, char* argv[])
//{
//	B* p = new B;
//	p->test();
//	p->func();
//	return 0;
//}

// 答案是B D




// 协变(了解)
//派生类重写基类虚函数时，与基类虚函数返回值类型不同。即基类虚函数返回基类对象的指针或者引
//用，派生类虚函数返回派生类对象的指针或者引用时，称为协变。协变的实际意义并不大，所以我们
//了解一下即可。
//class A {};
//class B : public A {};
//class Person {
//public:
//	virtual A* BuyTicket()
//	{
//		cout << "买票-全价" << endl;
//		return nullptr;
//	}
//};
//class Student : public Person {
//public:
//	virtual B* BuyTicket()
//	{
//		cout << "买票-打折" << endl;
//		return nullptr;
//	}
//};
//void Func(Person* ptr)
//{
//	ptr->BuyTicket();
//}
//int main()
//{
//	Person ps;
//	Student st;
//	Func(&ps);
//	Func(&st);
//	return 0;
//}


/*
析构函数的重写
基类的析构函数为虚函数, 此时派生类析构函数只要定义, 无论是否加virtual关键字, 都与基类的析
构函数构成重写, 虽然基类与派生类析构函数名字不同看起来不符合重写的规则, 实际上编译器对析
构函数的名称做了特殊处理, 编译后析构函数的名称统一处理成destructor, 所以基类的析构函数加了
vialtual修饰, 派生类的析构函数就构成重写。

下面的代码我们可以看到, 如果~A(), 不加virtual, 那么delete p2时只调用的A的析构函数, 没有调用
B的析构函数, 就会导致内存泄漏问题, 因为~B()中在释放资源。

注意 : 这个问题面试中经常考察, 大家一定要结合类似下面的样例才能讲清楚, 为什么基类中的析构
函数建议设计为虚函数。
*/
//class A
//{
//public:
//	virtual ~A()
//	{
//		cout << "~A()" << endl;
//	}
//};
//class B : public A {
//public:
//	virtual ~B()
//	{
//		cout << "~B()->delete:" << _p << endl;
//		delete _p;
//	}
//protected:
//	int* _p = new int[10];
//};
//// 只有派生类B的析构函数重写了A的析构函数，下面的delete对象调用析构函数，才能
//// 构成多态，才能保证p1和p2指向的对象正确的调用析构函数。
//int main()
//{
//	A* p1 = new A;
//	A* p2 = new B;
//	// 多态调用，指向谁，调用谁的析构函数
//	// p1->destructor() + operator delete(p1)
//	delete p1;
//	delete p2;
//	return 0;
//}

/*
override和final关键字
从上面可以看出, C++对虚函数重写的要求比较严格, 但是有些情况下由于疏忽, 比如函数名写错参数
写错等导致无法构成重写, 而这种错误在编译期间是不会报出的, 只有在程序运行时没有得到预期结
果才来debug会得不偿失, 因此C++11提供了override, 可以帮助用户检测是否重写。如果我们不想让
派生类重写这个虚函数, 那么可以用final去修饰。
*/
// error C3668: “Benz::Drive”: 包含重写说明符“override”的方法没有重写任何基类方法
//class Car {
//public:
//	virtual void Dirve()
//	{
//	}
//};
//class Benz :public Car {
//public:
//	virtual void Test() override { cout << "Benz-舒适" << endl; }
//};
//int main()
//{
//	return 0;
//}

// error C3248: “Car::Drive”: 声明为“final”的函数无法被“Benz::Drive”重写
//class Car
//{
//public:
//	virtual void Drive() final {}
//};
//class Benz :public Car
//{
//public:
//	virtual void Drive() { cout << "Benz-舒适" << endl; }
//};
//int main()
//{
//	return 0;
//}



/*
纯虚函数和抽象类
在虚函数的后面写上 = 0, 则这个函数为纯虚函数, 纯虚函数不需要定义实现(实现没啥意义因为要被
派生类重写, 但是语法上可以实现), 只要声明即可。包含纯虚函数的类叫做抽象类, 抽象类不能实例
化出对象, 如果派生类继承后不重写纯虚函数, 那么派生类也是抽象类。纯虚函数某种程度上强制了
派生类重写虚函数, 因为不重写实例化不出对象。
*/
//class Car
//{
//public:
//	virtual void Drive() = 0;
//};
//class Benz :public Car
//{
//public:
//	virtual void Drive()
//	{
//		cout << "Benz-舒适" << endl;
//	}
//};
//class BMW :public Car
//{
//public:
//	virtual void Drive()
//	{
//		cout << "BMW-操控" << endl;
//	}
//};
//int main()
//{
//	// 编译报错：error C2259: “Car”: 无法实例化抽象类
//	//Car car;
//	Car* pBenz = new Benz;
//	pBenz->Drive();
//	Car* pBMW = new BMW;
//	pBMW->Drive();
//	return 0;
//}
