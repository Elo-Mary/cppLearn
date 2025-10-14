#include<iostream>
#include<array>
#include<string>
#include<algorithm>
#include<vector>
using namespace std;


//template<class T>
//bool Less(const T& left, const T& right)
//{
//	return left < right;
//}
////特化（对原模板的特殊化处理）
//template<>
//bool Less<double*>(double* const& left, double* const& right)
//{
//	return *left < *right;
//}
//template<>
//bool Less<string*>(string* const& left, string* const& right)
//{
//	return *left < *right;
//}
//void test11()
//{
//	cout << Less(1, 2) << endl;
//	double* p1 = new double(2.2);
//	double* p2 = new double(1.1);
//	cout << Less(p1, p2) << endl;
//
//	string* s1 = new string("11");
//	string* s2 = new string("22");
//	cout << Less(s1, s2) << endl;
//	// 按照指针比较是毫无意义的，因为比较的是地址的大小
//	// 对某些类型进行特殊处理，就是特化
//}




template<class T1, class T2>
class Data
{
public:
	Data()
	{
		cout << "Data<T1, T2>" << endl;
	}
private:
	T1 _d1;
	T2 _d2;
};

// 全特化
template<>
class Data<int, char>
{
public:
	Data()
	{
		cout << "Data<int, char>" << endl;
	}
	void f1() {}
};
// 里面的成员变量和成员函数不一定要和模板一样，可以不同

// 偏特化：特化一部分参数
template<class T1>
class Data<T1, char>
{
public:
	Data()
	{
		cout << "Data<T1, char>" << endl;
	}
};

// 对参数进一步限制
template<class T1, class T2>
class Data<T1*, T2*>
{
public:
	Data()
	{
		cout << "Data<T1*, T2*>" << endl;
	}
	void f1()
	{
		T1 x1;
		cout << typeid(x1).name() << endl;
		cout << typeid(T2).name() << endl;
	}
};
template<class T1, class T2>
class Data<T1&, T2&>
{
public:
	Data()
	{
		cout << "Data<T1&, T2&>" << endl;
	}
	void f1()
	{
		T1 x1;
		cout << typeid(x1).name() << endl;
		cout << typeid(T2).name() << endl;
	}
};


void test12()
{
	Data<int, int> d1;
	Data<int, char> d2;
	d2.f1();
	Data<char, char> d3;
	//d3.f1(); //没有该方法


	Data<char*, char*> d4;
	Data<int*, char*> d5;
	Data<double*, double*> d6;
	d6.f1();

	Data<int&, int&> d7;
}





class Date
{
public:
	Date(int year = 1900, int month = 1, int day = 1)
		: _year(year)
		, _month(month)
		, _day(day)
	{
	}
	bool operator<(const Date& d)const
	{
		return (_year < d._year) ||
			(_year == d._year && _month < d._month) ||
			(_year == d._year && _month == d._month && _day < d._day);
	}
	bool operator>(const Date& d)const
	{
		return (_year > d._year) ||
			(_year == d._year && _month > d._month) ||
			(_year == d._year && _month == d._month && _day > d._day);
	}
	friend ostream& operator<<(ostream& _cout, const Date& d);
private:
	int _year;
	int _month;
	int _day;
};
ostream& operator<<(ostream& _cout, const Date& d)
{
	_cout << d._year << "-" << d._month << "-" << d._day;
	return _cout;
}
struct PDateLess
{
	bool operator()(const Date* p1, const Date* p2)
	{
		return *p1 < *p2;
	}
};
#include"priority_queue.h"
void test13()
{
	//my::priority_queue<Date*, vector<Date*>, PDateLess> q1;//显示实现仿函数控制比较逻辑
	my::priority_queue<Date*> q1; // 缺省仿函数针对Date*进行特化
	q1.push(new Date(2018, 10, 29));
	q1.push(new Date(2018, 10, 28));
	q1.push(new Date(2018, 10, 30));
	while (!q1.empty())
	{
		cout << *q1.top() << " ";
		q1.pop();
	}
	cout << endl;

	my::priority_queue<int*> q2;
	q2.push(new int(2));
	q2.push(new int(1));
	q2.push(new int(3));
	while (!q2.empty())
	{
		cout << *q2.top() << " ";
		q2.pop();
	}
	cout << endl;


	// 需求：
	// 其它指针都按照指向的对象比较，唯独char*按指针比较
	my::priority_queue<char*> q3;
	q3.push(new char('b'));
	q3.push(new char('c'));
	q3.push(new char('a'));
	while (!q3.empty())
	{
		cout << *q3.top() << " ";
		q3.pop();
	}
	cout << endl;

}


//int main()
//{
//	test13();
//	return 0;
//}
