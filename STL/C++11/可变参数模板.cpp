#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
using namespace std;

//  基本语法及原理

template <class ...Args>
void Print(Args&&... args)
{
	cout << sizeof...(args) << endl;
}

void test31()
{
	double x = 2.2;

	Print(); // 包里有0个参数
	Print(1); // 包里有1个参数
	Print(1, string("xxxxx")); // 包里有2个参数
	Print(1.1, string("xxxxx"), x); // 包里有3个参数
}

// 原理1：编译本质这里会结合引用折叠规则实例化出以下四个函数
//void Print();
//void Print(int&& arg1);
//void Print(int&& arg1, string&& arg2);
//void Print(double&& arg1, string&& arg2, double& arg3);

// 原理2：更本质去看没有可变参数模板，我们实现出这样的多个函数模板才能支持
// 这里的功能，有了可变参数模板，我们进一步被解放，他是类型泛化基础
// 上叠加数量变化，让我们泛型编程更灵活。
//void Print();
//template <class T1>
//void Print(T1&& arg1);
//template <class T1, class T2>
//void Print(T1&& arg1, T2&& arg2);
//template <class T1, class T2, class T3>
//void Print(T1&& arg1, T2&& arg2, T3&& arg3);
// ...



//  包扩展

// 编译时递归推导
void ShowList()
{
	cout << endl;
}

template <class T, class ...Args>
void ShowList(T x, Args... args)
{
	cout << x << " ";
	ShowList(args...);
}

template <class ...Args>
void Print1(Args... args)
{
	ShowList(args...);
}

void test32()
{
	double x = 2.2;
	Print1();
	Print1(1);
	Print1(1, string("xxx"));
	Print1(1.1, string("xxxx"), x);
}


template <class T>
const T& GetArg(const T& x)
{
	cout << x << " ";
	return x;
}
template <class ...Args>
void Arguments(Args... args)
{
}
template <class ...Args>
void Print2(Args... args)
{
	// 注意GetArg必须返回获得到的对象，这样才能组成参数包给Arguments
	Arguments(GetArg(args)...);//此处会将GetArg函数进行扩展
}

void test33()
{
	double x = 2.2;
	//Print2();
	//Print2(1);
	//Print2(1, string("xxx"));
	Print2(1.1, string("xxxx"), x); // c++17之前是不按顺序的
}
// 本质可以理解为编译器编译时，包的扩展模式
// 将上面的函数模板扩展实例化为下面的函数
//void Print(int x, string y, double z)
//{
// Arguments(GetArg(x), GetArg(y), GetArg(z));
//}


#include<list>
#include"list.h"
namespace my
{
	class string
	{
	public:
		typedef char* iterator;
		typedef const char* const_iterator;
		iterator begin()
		{
			return _str;
		}
		iterator end()
		{
			return _str + _size;
		}
		const_iterator begin() const
		{
			return _str;
		}
		const_iterator end() const
		{
			return _str + _size;
		}
		string(const char* str = "")
			:_size(strlen(str))
			, _capacity(_size)
		{
			cout << "string(char* str)-构造" << endl;
			_str = new char[_capacity + 1];
			strcpy(_str, str);
		}
		string(size_t n, char ch)
		{
			cout << "string(size_t n, char ch)-构造" << endl;
			_str = new char[n + 1];
			for (size_t i = 0; i < n; ++i)
				_str[i] = ch;
			_size = n;
			_capacity = n;
			_str[_size] = '\0';
		}

		void swap(string& s)
		{
			::swap(_str, s._str);
			::swap(_size, s._size);
			::swap(_capacity, s._capacity);
		}

		//拷贝构造
		string(const string& s)
			:_str(nullptr)
		{
			cout << "string(const string& s) -- 拷贝构造" << endl;
			reserve(s._capacity);
			for (auto ch : s)
			{
				push_back(ch);
			}
		}
		// 移动构造
		string(string&& s)
		{
			cout << "string(string&& s) -- 移动构造" << endl;
			swap(s);
		}
		string& operator=(const string& s)
		{
			cout << "string& operator=(const string& s) -- 拷贝赋值" <<
				endl;
			if (this != &s)
			{
				_str[0] = '\0';
				_size = 0;
				reserve(s._capacity);
				for (auto ch : s)
				{
					push_back(ch);
				}
			}
			return *this;
		}
		// 移动赋值
		string& operator=(string&& s)
		{
			cout << "string& operator=(string&& s) -- 移动赋值" << endl;
			swap(s); //右值引用是一个左值，因此可以作为参数传递被swap函数接收
			return *this;
		}
		~string()
		{
			cout << "~string() -- 析构" << endl;
			delete[] _str;
			_str = nullptr;
		}
		char& operator[](size_t pos)
		{
			return _str[pos];
		}
		void reserve(size_t n)
		{
			if (n > _capacity)
			{
				char* tmp = new char[n + 1];
				if (_str)
				{
					strcpy(tmp, _str);
					delete[] _str;
				}
				_str = tmp;
				_capacity = n;
			}
		}
		void push_back(char ch)
		{
			if (_size >= _capacity)
			{
				size_t newcapacity = _capacity == 0 ? 4 : _capacity *
					2;
				reserve(newcapacity);
			}
			_str[_size] = ch;
			++_size;
			_str[_size] = '\0';
		}
		string& operator+=(char ch)
		{
			push_back(ch);
			return *this;
		}
		const char* c_str() const
		{
			return _str;
		}
		size_t size() const
		{
			return _size;
		}

		bool operator<(const string& s) const
		{
			return strcmp(_str, s._str); //TODO
		}
	private:
		char* _str = nullptr;
		size_t _size = 0;
		size_t _capacity = 0;
	};
}

void test34()
{
	my::list<my::string> lt;
	cout << "*********************************" << endl;

	// 传左值，跟push_back一样，走拷贝构造
	my::string s1("111111111111");
	lt.emplace_back(s1);
	cout << "*********************************" << endl;

	// 右值，跟push_back一样，走移动构造
	lt.emplace_back(move(s1));//确保s1已经不再使用
	cout << "*********************************" << endl;

	// 直接把构造string参数包往下传，直接用string参数包构造string
	// 这里达到的效果是push_back做不到的
	lt.emplace_back("111111111111");	// 构造
	lt.push_back("111111111111");	// 构造+移动构造
	lt.emplace_back(10, 'x');	// 直接构造
	cout << "*********************************" << endl;
	cout << "*********************************" << endl;


	my::list<pair<my::string, int>> lt1;
	cout << "*********************************" << endl;

	// 跟push_back一样
	// 构造pair + 拷贝/移动构造pair到list的节点中data上
	pair<my::string, int> kv("苹果", 1);
	lt1.emplace_back(kv);
	lt1.emplace_back("苹果", 1);
	lt1.push_back({ "苹果", 1 });
	cout << "*********************************" << endl;

	// 跟push_back一样
	lt1.emplace_back(move(kv));//确保kv已经不再使用
	cout << "*********************************" << endl;

	// 直接把构造pair参数包往下传，直接用pair参数包构造pair
	// 这里达到的效果是push_back做不到的
	lt1.emplace_back("苹果", 1);
	cout << "*********************************" << endl;
}

//int main()
//{
//	test34();
//	return 0;
//}