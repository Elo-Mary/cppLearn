#include <iostream>
using namespace std;

//对于编译器:
//d1.Print()     -->    d1.Print(&d1)
//void Print()   -->    void Print(Date* const this)
//编译器编译后，类的成员函数默认都会在形参第一个位置，增加一个当前类类型的指针，叫做this
//指针。比如Date类的Init的真实原型为， void Init(Date* const this, int year, int month, int day)

//class Date {
//public:
//	void Init(int year, int month, int day) {
//		_year = year;
//		_month = month;
//		_day = day;
//	}
//	void Print() {
//		cout << this << endl;		//打印地址
//		cout << this->_year << ' ' << this->_month << ' ' << this->_day << endl;	//不能用Java里的.来调用,要用->
//	}
//
//private:
//	int _year, _month, _day;
//};
//
//int main()
//{
//	Date d1;
//	cout << &d1 << endl;
//
//	d1.Init(2025, 7, 14);
//	d1.Print();
//
//	return 0;
//}



//例题:
//1.下面程序编译运行结果是（）
//A、编译报错 B、运行崩溃 C、正常运行
//class A
//{
//public:
//	void Print()
//	{
//		cout << "A::Print()" << endl;
//	}
//private:
//	int _a;
//};
//int main()
//{
//	A* p = nullptr;
//	p->Print();
//	return 0;
//}
//答案: c
//因为方法内部没有对指针进行解引用,因此空指针也没有导致运行崩溃
//对指针的解引用是运行时进行,因此A的编译不可能选


//2.(题目与选项同上)
//class A
//{
//public:
//	void Print()
//	{
//		cout << "A::Print()" << endl;
//		cout << _a << endl;
//	}
//private:
//	int _a;
//};
//int main()
//{
//	A* p = nullptr;
//	p->Print();
//	return 0;
//}
//答案: b
//运行时对空指针进行了解引用,运行崩溃

//3.(同上)
//class A
//{
//public:
//	void Print()
//	{
//		cout << this << endl;
//		cout << "A::Print()" << endl;
//	}
//private:
//	int _a;
//};
//int main()
//{
//	A* p = nullptr;
//	(*p).Print();
//	return 0;
//}
//答案: c
//虽然在Print方法中打印了this,但是也仅仅打印了this(空指针0000地址)的值,没有进行解引用,因此不会崩溃



//4. this指针存在内存哪个区域的()
//A.栈 B.堆 C.静态区 D.常量区 E.对象里面

//答案:a
//思考Java的机制,this指针就是对象的地址,因此对象是单独存在一个地方,栈里面是通过地址(this)来进行调用的
//同时,前面计算对象大小时也可知,对象里面并没有计算到this指针的大小,因此也不存在于对象之中
//注:不同平台也有不同,有时候会存在寄存器中
//其中,方法/函数存在常量区(数据段,代码段)

