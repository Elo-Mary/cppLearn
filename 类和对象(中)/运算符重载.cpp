#include<iostream>
using namespace std;
// 编译报错：“operator +”必须至少有一个类类型的形参
int operator+(int x, int y)
{
	return x - y;
}
class A
{
public:
	void func()
	{
		cout << "A::func()" << endl;
	}
};
typedef void(A::* PF)(); //成员函数指针类型
int main()
{
	// C++规定成员函数要加&才能取到函数指针
	PF pf = &A::func;
	A obj;//定义ob类对象temp
	// 对象调用成员函数指针时，使用.*运算符
	(obj.*pf)();
	return 0;
}






class Date
{
public:
	Date(int year = 1, int month = 1, int day = 1)
	{
		_year = year;
		_month = month;
		_day = day;
	}
	void Print()
	{
		cout << _year << "-" << _month << "-" << _day << endl;
	}
	//private:
	int _year;
	int _month;
	int _day;
};
// 重载为全局的面临对象访问私有成员变量的问题
// 有几种方法可以解决：
// 1、成员放公有 (不推荐)
// 2、Date提供getxxx函数 (同Java)
// 3、友元函数
// 4、重载为成员函数
bool operator==(const Date& d1, const Date& d2)//加const的好处: 1.避免修改  2.防止权限放大
{
	return d1._year == d2._year
		&& d1._month == d2._month
		&& d1._day == d2._day;
}
int main()
{
	Date d1(2024, 7, 5);
	Date d2(2024, 7, 6);

	// 运算符重载函数可以显式调用
	operator==(d1, d2);
	// 编译器会转换成 operator==(d1, d2);
	d1 == d2;
	return 0;
}


//最推荐的方法是将重载设为成员函数
//但是有一个注意点:
//如果一个重载运算符函数是成员函数，则它的第一个运算对象默认传给隐式的this指针，因此运算
//符重载作为成员函数时，参数比运算对象少一个
class Date
{
public:
	Date(int year = 1, int month = 1, int day = 1)
	{
		_year = year;
		_month = month;
		_day = day;
	}
	void Print()
	{
		cout << _year << "-" << _month << "-" << _day << endl;
	}
	bool operator==(const Date& d)		//前面有一个隐藏的this指针
	{
		return _year == d._year
			&& _month == d._month
			&& _day == d._day;
	}
	Date& operator++()
	{
		cout << "前置++" << endl;
		//...
		return *this;
	}
	Date operator++(int)
	{
		Date tmp;
		cout << "后置++" << endl;
		//...
		return tmp;
	}
private:
	int _year;
	int _month;
	int _day;
};
int main()
{
	Date d1(2024, 7, 5);
	Date d2(2024, 7, 6);

	// 运算符重载函数可以显式调用
	d1.operator==(d2);

	// 编译器会转换成 d1.operator==(d2);
	d1 == d2;

	// 编译器会转换成 d1.operator++();
	++d1;

	// 编译器会转换成 d1.operator++(0);
	d1++;

	return 0;
}

//重载操作符至少有一个类类型参数，不能通过运算符重载改变内置类型对象的含义，如： int operator+(int x, int y)

//其中 .*   ::   sizeof   ?:   .   这5个运算符不能重载
// 
//简单讲解 .* 运算符
class A {
public:
	void func() {}
};
void f() {}
int main()
{
	void(*func1)() = f;//普通函数指针
	(*func1)();

	void(A:: * func2)() = &A::func;//1.要写类域   2.成员函数要写取地址符
	A aa;
	(aa.*func2)();//要通过类的实例化对象调用

	return 0;
}
// (函数指针几乎被C++抛弃了)



// 数组[]重载
class SeqList
{
public:
	int& operator[](size_t i) //要用 int& 因为不应当发生拷贝
	{
		return _a[i];
	}
private:
	int _a[10];
	int _size;
};
int main() 
{
	SeqList s;
	for (size_t i = 0; i < 10; i++) {
		s[i] = i; //使用 int& 使得这里可以进行赋值操作,否则就是在给一个临时变量赋值,导致报错
		s.operator[](i) = i; //直接调用
	}
}
//在C++中，重载[]运算符时返回值类型为int&（引用）而非int（值类型），主要是为了实现以下关键功能：
//1. 支持左值操作（可修改容器元素）
//2. 避免不必要的拷贝
//3. 保持与原生数组行为一致

