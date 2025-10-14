//赋值运算符重载的特点：
//1. 赋值运算符重载是一个运算符重载，规定必须重载为成员函数。
//   赋值运算符重载的参数建议写成 const 当前类类型引用，否则会传值传参会有拷贝。
//2. 有返回值，且建议写成当前类类型引用，引用返回可以提高效率，有返回值的目的是为了支持连续赋值场景。
//3. 没有显式实现时，编译器会自动生成一个默认赋值运算符重载，默认赋值运算符重载行为跟默认拷贝构造函数类似，
//   对内置类型成员变量会完成值拷贝 / 浅拷贝（一个字节一个字节的拷贝），对自定义类型成员变量会调用他的赋值重载函数。
//4. 像 Date 这样的类成员变量全是内置类型且没有指向什么资源，编译器自动生成的赋值运算符重载就可以完成需要的拷贝，所以不需要我们显式实现赋值运算符重载。
//   像 Stack 这样的类，虽然也都是内置类型，但是 _a 指向了资源，编译器自动生成的赋值运算符重载完成的值拷贝 / 浅拷贝不符合我们的需求，
//   所以需要我们自己实现深拷贝（对指向的资源也进行拷贝）。
//   像 MyQueue 这样的类型内部主要是自定义类型 Stack 成员，编译器自动生成的赋值运算符重载会调用 Stack 的赋值运算符重载，也不需要我们显式实现 MyQueue 的赋值运算符重载。
//   这里还有一个小技巧，如果一个类显式实现了析构并释放资源，那么它就需要显式写赋值运算符重载，否则就不需要。


#include<iostream>
using namespace std;
class Date
{
public:
	Date(int year = 1, int month = 1, int day = 1)
	{
		_year = year;
		_month = month;
		_day = day;
	}
	Date(const Date& d)
	{
		cout << " Date(const Date& d)" << endl;
		_year = d._year;
		_month = d._month;
		_day = d._day;
	}
	// 传引用返回减少拷贝
	// d1 = d2;
	Date& operator=(const Date& d)
	{
		// 不要检查自己给自己赋值的情况
		if (this != &d)
		{
			_year = d._year;
			_month = d._month;
			_day = d._day;
		}
		// d1 = d2表达式的返回对象应该为d1，也就是*this
		return *this;
	}
	void Print()
	{
		cout << _year << "-" << _month << "-" << _day << endl;
	}
private:
	int _year;
	int _month;
	int _day;
};
int main()
{
	Date d1(2024, 7, 5);
	Date d2(d1);
	Date d3(2024, 7, 6);
	d1 = d3;
	// 需要注意这里是拷贝构造，不是赋值重载
	// 请牢牢记住赋值重载完成两个已经存在的对象直接的拷贝赋值
	// 而拷贝构造用于一个对象拷贝初始化给另一个要创建的对象
	Date d4 = d1;
	return 0;
}

