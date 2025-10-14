//之前我们实现构造函数时，初始化成员变量主要使用函数体内赋值，构造函数初始化还有一种方式，就是初始化列表，
// 初始化列表的使用方式是以一个冒号开始，接着是一个以逗号分隔的数据成员列表，每个"成员变量"后面跟一个放在括号中的初始值或表达式。
// 
//每个成员变量在初始化列表中只能出现一次，语法理解上初始化列表可以认为是每个成员变量定义初始化的地方。
// 
//引用成员变量，const成员变量，没有默认构造的类类型变量，必须放在初始化列表位置进行初始化，否则会编译报错。
// 
//C++11支持在成员变量声明的位置给缺省值，这个缺省值主要是给没有显示在初始化列表初始化的成员使用的。
// 
//尽量使用初始化列表初始化，因为那些你不在初始化列表初始化的成员也会走初始化列表，
// 如果这个成员在声明位置给了缺省值，初始化列表会用这个缺省值初始化。
// 如果你没有给缺省值，对于没有显示在初始化列表初始化的内置类型成员是否初始化取决于编译器，C++并没有规定。
// 对于没有显示在初始化列表初始化的自定义类型成员会调用这个成员类型的默认构造函数，如果没有默认构造会编译错误。
// 
//初始化列表中按照成员变量在类中声明顺序进行初始化，跟成员在初始化列表出现的的先后顺序无关。建议声明顺序和初始化列表顺序保持一致
#include<iostream>
using namespace std;

class Time
{
public:
	Time(int hour)
		:_hour(hour)
	{
		cout << "Time()" << endl;
	}
private:
	int _hour;
};
class Date
{
public:
	Date(int& x, int year = 1, int month = 1, int day = 1)
		:_year(year)
		,_month(month)
		,_day(day)
		,_ref(x)
		,_i(1)
		,_t(2)
	{
		//引用成员变量，const成员变量，没有默认构造的类类型变量，必须放在初始化列表位置进行初始化(或者给缺省值)
	}

private:
	//初始化赋值的顺序永远是按声明顺序走的
	int _year = 2000; //缺省值
	int _month;
	int _day;
	int& _ref;
	const int _i = 1;
	Time _t;
};


//以后优先考虑使用初始化列表,但是也不代表函数体没用,比如
class AA
{
public:
	AA() 
	{
		memset(_ptr, 0, 40);
		//调用函数或连接数据库之类的复杂情况,还是要用函数体
	}
private:
	int _ptr[10];
};
//实际应用举例:
class Stack
{
public:
	Stack(int n = 4)
		:_a((int*)malloc(sizeof(int)* n))
		, _top(0)
		, _capacity(n)
	{
		if (nullptr == _a) {
			perror("malloc wrong");
			return;
		}
	}
private:
	int* _a;
	int _top;
	int _capacity;
};
class MyQueue
{
public:
	MyQueue(int n = 4)
		:_pushst(n)
		,_popst(n)
		,_size(0)
	{}
private:
	Stack _pushst;
	Stack _popst;
	int _size;
};


//双向循环链表
struct DListNode
{
	DListNode* _next;
	DListNode* _prev;
	int _val;
};
class DList
{
public:
	DList()
		:_head((DListNode*)malloc(sizeof(DListNode)))
	{
		if (_head == nullptr) {
			perror("malloc wrong");
			return;
		}
		_head->_next = _head;
		_head->_prev = _head;
	}
private:
	DListNode* _head;
};



//练习: 下面程序运行后输出什么
class A
{
public:
	A(int a)
		:_a1(a)
		, _a2(_a1)
	{
	}
	void Print() {
		cout << _a1 << " " << _a2 << endl;
	}
private:
	int _a2 = 2;
	int _a1 = 2;
};
int main()
{
	A aa(1);
	aa.Print();
}



//答案:
// 1 随机值
//因为 _a2 在初始化列表显示构造,因此缺省值失效

