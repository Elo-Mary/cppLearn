#define _CRT_SECURE_NO_WARNINGS 1
#include<iostream>
#include<string>
#include<list>
#include<assert.h>
using namespace std;

// 左值与右值

/*
左值是一个表示数据的表达式(如变量名或解引用的指针)，一般是有持久状态，存储在内存中，我
们可以获取它的地址，左值可以出现赋值符号的左边，也可以出现在赋值符号右边。定义时const
修饰符后的左值，不能给他赋值，但是可以取它的地址.

右值也是一个表示数据的表达式，要么是字面值常量、要么是表达式求值过程中创建的临时对象
等，右值可以出现在赋值符号的右边，但是不能出现出现在赋值符号的左边，右值不能取地址。

值得一提的是，左值的英文简写为lvalue，右值的英文简写为rvalue。传统认为它们分别是left
value、rightvalue 的缩写。现代C++中，lvalue 被解释为loactor value的缩写，可意为存储在内
存中、有明确存储地址可以取地址的对象，而 rvalue 被解释为 read value，指的是那些可以提供
数据值，但是不可以寻址，例如: 临时变量，字面量常量，存储于寄存器中的变量等，也就是说左
值和右值的核心区别就是能否取地址。
*/

void test21()
{
	// 左值：可以取地址
	// 以下的p、b、c、*p、s、s[0]就是常见的左值
	int* p = new int(0);
	int b = 1;
	const int c = b;
	*p = 10;
	string s("111111");
	s[0] = 'x';
	cout << &c << endl;
	cout << (void*)&s[0] << endl;

	// 右值：不能取地址
	double x = 1.1, y = 2.2;
	// 以下几个10、x + y、fmin(x, y)、string("11111")都是常见的右值
	10;
	x + y;
	fmin(x, y);
	string("11111");
	//cout << &10 << endl;
	//cout << &(x+y) << endl;
	//cout << &(fmin(x, y)) << endl;
	//cout << &string("11111") << endl;
}



// 左值引用与右值引用

void test22()
{
	int* p = new int(0);
	int b = 1;
	const int c = b;
	*p = 10;
	string s("111111");
	s[0] = 'x';
	double x = 1.1, y = 2.2;

	// 左值引用给左值取别名
	int& r1 = b;
	int*& r2 = p;
	int& r3 = *p;
	string& r4 = s;
	char& r5 = s[0];

	// 右值引用给右值取别名
	int&& rr1 = 10;
	double&& rr2 = x + y;
	double&& rr3 = fmin(x, y);
	string&& rr4 = string("11111");

	// 左值引用不能直接引用右值，但是const左值引用可以引用右值
	const int& rx1 = 10;
	const double& rx2 = x + y;
	const double& rx3 = fmin(x, y);
	const string& rx4 = string("11111");

	// 右值引用不能直接引用左值，但是右值引用可以引用move(左值)
	int&& rrx1 = move(b);
	int*&& rrx2 = move(p);
	int&& rrx3 = move(*p);
	string&& rrx4 = move(s);
	string&& rrx5 = (string&&)s;

	// b、r1、rr1都是变量表达式，都是左值
	cout << &b << endl;
	cout << &r1 << endl;
	cout << &rr1 << endl;

	// 这里要注意的是，rr1的属性是左值，所以不能再被右值引用绑定，除非move一下
	int& r6 = r1;
	// int&& rrx6 = rr1;
	int&& rrx6 = move(rr1);
}



// 左值和右值的参数匹配
// move(): https://legacy.cplusplus.com/reference/utility/move/

void f(int& x)
{
	std::cout << "左值引用重载 f(" << x << ")\n";
}
void f(const int& x)
{
	std::cout << "到 const 的左值引用重载 f(" << x << ")\n";
}
void f(int&& x)
{
	std::cout << "右值引用重载 f(" << x << ")\n";
}
void test23()
{
	int i = 1;
	const int ci = 2;
	f(i); // 调用 f(int&)
	f(ci); // 调用 f(const int&)
	f(3); // 调用 f(int&&)，如果没有 f(int&&) 重载则会调用 f(const int&)
	f(std::move(i)); // 调用 f(int&&)

	// 右值引用变量在用于表达式时是左值
	int&& x = 1;
	f(x); // 调用 f(int& x)
	f(std::move(x)); // 调用 f(int&& x)
}



void test25()
{
	// 左值引用可以无限取别名
	int i = 0;
	int& r1 = i;
	int& r2 = i;

	int&& rr1 = 10;
	//int&& rr2 = rr1;//无法将右值引用绑定到左值
	int&& rr2 = move(rr1);
	int&& rr3 = (int&&)rr1;
	//需要注意的是变量表达式都是左值属性，也就意味着一个右值被右值引用绑定后，右值引用变量变
	//量表达式的属性是左值
}



// 引用延长生命周期

int test26()
{
	std::string s1 = "Test";
	// std::string&& r1 = s1;			// 错误：不能绑定到左值
	const std::string& r2 = s1 + s1;	// OK：	 到 const 的左值引用延长生命周期
	// r2 += "Test";					// 错误：不能通过到 const 的引用修改
	std::string&& r3 = s1 + s1;			// OK：  右值引用延长生存期
	r3 += "Test";						// OK：  能通过到非 const 的引用修改
	std::cout << r3 << '\n';
	return 0;
}

// 移动赋值与移动构造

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
			assert(pos < _size);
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

	string addStrings(string num1, string num2)
	{
		string str;
		int end1 = num1.size() - 1, end2 = num2.size() - 1;
		int next = 0;
		while (end1 >= 0 || end2 >= 0)
		{
			int val1 = end1 >= 0 ? num1[end1--] - '0' : 0;
			int val2 = end2 >= 0 ? num2[end2--] - '0' : 0;
			int ret = val1 + val2 + next;
			next = ret / 10;
			ret = ret % 10;
			str += ('0' + ret);
		}
		if (next == 1)
			str += '1';
		reverse(str.begin(), str.end());
		cout << "******************************" << endl;
		return str;
	}
}

void test24()
{
	my::string s1("xxxxx");

	// 拷贝构造
	my::string s2 = s1;

	// 构造+移动构造，优化后直接构造
	my::string s3 = my::string("yyyyy");

	// 移动构造
	my::string s4 = move(s1);
	cout << "******************************" << endl;

	my::string ret = my::addStrings("11111", "2222");
}


#include "list.h"
void test27()
{
	//std::list<my::string> lt;
	my::list<my::string> lt;
	//左值
	my::string s1("111111111111111111111");
	lt.push_back(s1);	//拷贝构造
	cout << "*************************" << endl;

	//右值
	lt.push_back(my::string("22222222222222222222222222222"));	//移动构造
	cout << "*************************" << endl;

	lt.push_back("3333333333333333333333333333");	//移动构造
	cout << "*************************" << endl;

	lt.push_back(move(s1));		//移动构造，且s1资源被转移
	cout << "*************************" << endl;
}


/*
C++11以后，进一步对类型进行了划分，右值被划分纯右值(pure value，简称prvalue)和将亡值
(expiring value，简称xvalue)。
纯右值是指那些字面值常量或求值结果相当于字面值或是一个不具名的临时对象。如： 42、
true、nullptr 或者类似 str.substr(1, 2)、str1 + str2 传值返回函数调用，或者整
形 a，b，a++，a + b 等。纯右值和将亡值C++11中提出的，C++11中的纯右值概念划分等价于
C++98中的右值。
将亡值是指返回右值引用的函数的调用表达式和转换为右值引用的转换函数的调用表达，如
move(x)、static_cast<X&&>(x)
泛左值(generalized value，简称glvalue)，泛左值包含将亡值和左值
https://en.cppreference.com/w/cpp/language/value_category.html
*/



//  引用折叠

void test28()
{
	typedef int& lref;
	//typedef int&& rref;
	using rref = int&&;

	int n = 0;

	lref& r1 = n; // r1 的类型是 int&
	lref&& r2 = n; // r2 的类型是 int&
	rref& r3 = n; // r3 的类型是 int&
	rref&& r4 = 1; // r4 的类型是 int&&
	//只有右值引用的右值引用会折叠为右值引用，其余都折叠为左值引用
}

// 由于引用折叠限定，f1实例化以后总是一个左值引用
template<class T>
void f1(T& x)
{
}
// 由于引用折叠限定，f2实例化后可以是左值引用，也可以是右值引用，又称万能引用
template<class T>
void f2(T&& x)
{
}
void test29()
{
	int n = 0;

	// 没有折叠->实例化为void f1(int& x)
	f1<int>(n);
	//f1<int>(0); // 报错，因为f1没有const，因此只能传左值引用。不能传右值

	// 折叠->实例化为void f1(int& x)
	f1<int&>(n);
	//f1<int&>(0); // 报错，左值引用的左值引用依然是左值，不能传右值

	// 折叠->实例化为void f1(int& x)
	f1<int&&>(n);
	//f1<int&&>(0); // 报错，左值引用的左值引用的左值引用依然是左值，不能传右值

	// 折叠->实例化为void f1(const int& x)
	f1<const int&>(n);
	f1<const int&>(0); // 折叠为const左值引用，因此左右值都能传

	// 折叠->实例化为void f1(const int& x)
	f1<const int&&>(n);
	f1<const int&&>(0); //const右值引用的左值引用是const左值引用，因此左右值都能传

	// 没有折叠->实例化为void f2(int&& x)
	//f2<int>(n); // 报错，没有折叠直接是右值引用，不能传左值
	f2<int>(0);

	// 折叠->实例化为void f2(int& x)
	f2<int&>(n);
	//f2<int&>(0); // 报错，左值引用的右值引用是左值

	// 折叠->实例化为void f2(int&& x)
	//f2<int&&>(n); // 报错，右值引用的右值引用是右值
	f2<int&&>(0);
}

// 万能引用：既可以实例化出左值引用的版本，也可以实例化右值引用的版本
// 传左值就推导int&，变成int&；传右值就推导int，变成int&&
template<class T>
void Function(T&& t)
{
	int a = 0;
	T x = a;
	//x++;
	cout << &a << endl;
	cout << &x << endl << endl;
}
void test210()
{
	// 10是右值，推导出T为int，模板实例化为void Function(int&& t)
	Function(10); // 右值

	int a;
	// a是左值，推导出T为int&，引用折叠，模板实例化为void Function(int& t)
	Function(a); // 左值

	// std::move(a)是右值，推导出T为int，模板实例化为void Function(int&& t)
	Function(std::move(a)); // 右值

	const int b = 8;
	// b是左值，推导出T为const int&，引用折叠，模板实例化为void Function(const int&t)
	// 所以Function内部会编译报错，x不能++
	Function(b); // const 左值

	// std::move(b)右值，推导出T为const int，模板实例化为void Function(const int&&t)
	// 所以Function内部会编译报错，x不能++
	Function(std::move(b)); // const 右值
}
//只有函数模板才能构成万能引用，类中的不是（参考list.h第168行push_back方法）



//  完美转发
//https://legacy.cplusplus.com/reference/utility/forward/

void Fun(int& x) { cout << "左值引用" << endl; }
void Fun(const int& x) { cout << "const 左值引用" << endl; }
void Fun(int&& x) { cout << "右值引用" << endl; }
void Fun(const int&& x) { cout << "const 右值引用" << endl; }
template<class T>
void Function1(T&& t)
{
	//Fun(t);
	Fun(forward<T>(t));
}
void test211()
{
	// 10是右值，推导出T为int，模板实例化为void Function(int&& t)
	Function1(10); // 右值

	int a;
	// a是左值，推导出T为int&，引用折叠，模板实例化为void Function(int& t)
	Function1(a); // 左值

	// std::move(a)是右值，推导出T为int，模板实例化为void Function(int&& t)
	Function1(std::move(a)); // 右值

	const int b = 8;
	// a是左值，推导出T为const int&，引用折叠，模板实例化为void Function(const int&t)
	Function1(b); // const 左值

	// std::move(b)右值，推导出T为const int，模板实例化为void Function(const int&&t)
	Function1(std::move(b)); // const 右值
}


//int main()
//{
//	test211();
//	return 0;
//}