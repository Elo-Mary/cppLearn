#include<queue>
#include<iostream>
#include<algorithm>
#include<vector>
#include<list>
#include"priority_queue.h"
using namespace std;

void test_priority_queue()
{
	//类+模板+仿函数
	//默认是大的优先级高
	//priority_queue<int> pq;
	priority_queue<int, vector<int>, greater<int>> pq;
	pq.push(4);
	pq.push(1);
	pq.push(6);
	pq.push(9);
	pq.push(4);
	while (!pq.empty())
	{
		cout << pq.top() << " ";
		pq.pop();
	}
	cout << endl;

	vector<int> v = { 3,2,6,1,7 };
	sort(v.begin(), v.end(), greater<int>());
	for (auto& e : v)
		cout << e << " ";
	cout << endl;
}

void test_my_priority_queue()
{
	//my::priority_queue<int> pq;

	vector<int> v = { 3,2,6,1,7 };
	my::priority_queue<int> pq(v.begin(), v.end());
	pq.push(4);
	pq.push(1);
	pq.push(6);
	pq.push(9);
	pq.push(4);

	while (!pq.empty())
	{
		cout << pq.top() << " ";
		pq.pop();
	}
	cout << endl;
}

//仿函数/函数对象
bool lessFunc(int x, int y)//函数指针的坑太多，并且类模板无法使用函数指针
{
	return x < y;
}
//类模板需要类，因此抛弃了函数指针，使用函数对象/仿函数
//template<class T>
//class Less
//{
//public:
//	bool operator()(const T& x, const T& y)
//	{
//		return x < y;
//	}
//};
//template<class T>
//class Greater
//{
//public:
//	bool operator()(const T& x, const T& y)
//	{
//		return x > y;
//	}
//};
void test1()
{
	Less<int> lessFunc;
	cout << lessFunc(1, 2) << endl;
	cout << lessFunc.operator()(1, 2) << endl;//本质
}

//改造冒泡排序
template<class T, class Compare>
void BubbleSort(T* a, int n, Compare com)
{
	int exchange = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n - i - 1; j++)
		{
			//if (a[j + 1] < a[j])
			if (com(a[j + 1], a[j]))
			{
				exchange = 1;
				swap(a[j], a[j + 1]);
			}
		}
		if (exchange == 0)
			break;
	}
}
void test2()
{
	int a[] = { 2,3,4,6,8,3,2 };
	BubbleSort(a, 7, Less<int>());
	for (auto& e : a)
		cout << e << " ";
	cout << endl;
	BubbleSort(a, 7, Greater<int>());
	for (auto& e : a)
		cout << e << " ";
	cout << endl;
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
void test3()
{
	// 大堆，需要用户在自定义类型中提供<的重载
	my::priority_queue<Date> q1;
	q1.push(Date(2018, 10, 29));
	q1.push(Date(2018, 10, 28));
	q1.push(Date(2018, 10, 30));
	cout << q1.top() << endl;
	// 如果要创建小堆，需要用户提供>的重载
	my::priority_queue<Date, vector<Date>, greater<Date>> q2;
	q2.push(Date(2018, 10, 29));
	q2.push(Date(2018, 10, 28));
	q2.push(Date(2018, 10, 30));
	cout << q2.top() << endl;
	//假如一个类不制裁比较大小，那么可以自己写一个仿函数进行调用
}
struct PDateLess
{
	bool operator()(const Date* p1, const Date* p2)
	{
		return *p1 < *p2;
	}
};
void test3_1()
{
	my::priority_queue<Date*> q1;
	q1.push(new Date(2018, 10, 29));
	q1.push(new Date(2018, 10, 28));
	q1.push(new Date(2018, 10, 30));
	while (!q1.empty())
	{
		cout << *q1.top() << " ";
		q1.pop();
	}
	cout << endl;
	// 可以发现，这里是用指针地址的大小来进行排序的
	// 因此会导致每次运行结果不一样，因为开辟的地址不一定按顺序
	// 此时可以自己写比较函数来进行比较
	my::priority_queue<Date*, vector<Date*>, PDateLess> q2;
	q2.push(new Date(2018, 10, 29));
	q2.push(new Date(2018, 10, 28));
	q2.push(new Date(2018, 10, 30));
	while (!q2.empty())
	{
		cout << *q2.top() << " ";
		q2.pop();
	}
	cout << endl;
}

struct OP1//用来查找第一个偶数
{
	bool operator()(int x)
	{
		return x % 2 == 0;
	}
};
struct OP2//给值乘2
{
	int operator()(int x)
	{
		return x * 2;
	}
};
void test4()
{
	int a[] = { 1,3,3,4,5,6,7,1 };
	auto it = find_if(a, a + 7, OP1());
	cout << *it << endl;

	vector<int> v = { 1,2,3,4,5,6,7 };
	transform(v.begin(), v.end(), v.begin(), OP2());
	for (auto& e : v)
		cout << e << " ";
	cout << endl;
}

int main()
{
	//test_priority_queue();
	//test_my_priority_queue();
	test4();

	return 0;
}
