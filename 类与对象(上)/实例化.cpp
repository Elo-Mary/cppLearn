#include <iostream>
using namespace std;
//类的成员函数不占内存空间, 仅成员变量占
//cpp中的类也要和C语言一样考虑内存对齐

//class Date {
//public:
//	void Init(int year, int month, int day) {		//函数指针是相同的,不需要独立空间(可结合java的加载类进行理解)
//		_year = year;
//		_month = month;
//		_day = day;
//	}
//	void Print() {
//		cout << _year << ' ' << _month << ' ' << _day << endl;
//	}
//
//private:
//	int _year, _month, _day;		//变量在实例化后,每个实例化对象都需要单独的空间进行存储
//};
//int main()
//{
//	Date d1;
//	Date d2;
//	d1.Init(2021, 10, 1);
//	d2.Init(2022, 11, 2);
//	cout << sizeof(Date) << endl;	//均为12
//	cout << sizeof(d1) << endl;
//	cout << sizeof(d2) << endl;
//	//d1.Print();
//	//d2.Print();
//	return 0;
//}



//class A
//{
//public:
//	void Print()
//	{
//		cout << _ch << endl;
//	}
//private:
//	char _ch;
//	int _i;
//};
//class B
//{
//public:
//	void Print()
//	{
//		//...
//	}
//};
//class C
//{
//};
//int main()
//{
//	A a;
//	B b;
//	C c;
//	cout << sizeof(a) << endl;
//	cout << sizeof(b) << endl;
//	cout << sizeof(c) << endl;
//	return 0;
//}
//打印结果: 8 1 1
//至少一个字节,防止实例化时对象没空间/没地址
//为什么要内存对齐:
//以空间换时间


