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
	// 编译报错：error C2652: “Date”: 非法的复制构造函数: 第一个参数不应是“Date”
	//Date(Date d)
	Date(const Date& d)//必须是引用
	{
		_year = d._year;
		_month = d._month;
		_day = d._day;
	}
	Date(Date* d)//从汇编的层次上来说,引用就是指针,但是写成这样,使用时就要Date d2(&d1),看起来很奇怪,因此这样写只能称为一个普通的构造,不能称为拷贝构造
	{
		_year = d->_year;
		_month = d->_month;
		_day = d->_day;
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

void Func1(Date d)
{
	cout << &d << endl;
	d.Print();
}
// Date Func2()
Date& Func2()
{
	Date tmp(2024, 7, 5);
	tmp.Print();
	return tmp;
}

int main()
{
	Date d1(2024, 7, 5);

	// C++规定自定义类型对象进行拷贝行为必须调用拷贝构造，所以这里传值传参要调用拷贝构造
	// 所以这里的d1传值传参给d要调用拷贝构造完成拷贝，传引用传参可以较少这里的拷贝
	Func1(d1);//这里先执行了d1的拷贝构造,再调用的Func1
	cout << &d1 << endl;

	// 这里可以完成拷贝，但是不是拷贝构造，只是一个普通的构造
	Date d2(&d1);
	d1.Print();
	d2.Print();

	//这样写才是拷贝构造，通过同类型的对象初始化构造，而不是指针
	Date d3(d1);
	d2.Print();
	// 也可以这样写，这里也是拷贝构造
	Date d4 = d1;
	d2.Print();
	// Func2返回了一个局部对象tmp的引用作为返回值
	// Func2函数结束，tmp对象就销毁了，相当于了一个野引用
	Date ret = Func2();
	ret.Print();
	return 0;
}







#include<iostream>
using namespace std;
typedef int STDataType;
class Stack
{
public:
	Stack(int n = 4)
	{
		_a = (STDataType*)malloc(sizeof(STDataType) * n);
		if (nullptr == _a)
		{
			perror("malloc申请空间失败");
			return;
		}
		_capacity = n;
		_top = 0;
	}
	Stack(const Stack& st)
	{
		// 需要对_a指向资源创建同样大的资源再拷贝值
		_a = (STDataType*)malloc(sizeof(STDataType) * st._capacity);
		if (nullptr == _a)
		{
			perror("malloc申请空间失败!!!");
			return;
		}
		memcpy(_a, st._a, sizeof(STDataType) * st._top);
		_top = st._top;
		_capacity = st._capacity;
	}
	void Push(STDataType x)
	{
		if (_top == _capacity)
		{
			int newcapacity = _capacity * 2;
			STDataType* tmp = (STDataType*)realloc(_a, newcapacity * sizeof(STDataType));
			if (tmp == NULL)
			{
				perror("realloc fail");
				return;
			}
			_a = tmp;
			_capacity = newcapacity;
		}
		_a[_top++] = x;
	}
	~Stack()
	{
		cout << "~Stack()" << endl;
		free(_a);
		_a = nullptr;
		_top = _capacity = 0;
	}
private:
	STDataType* _a;
	size_t _capacity;
	size_t _top;

};
// 两个Stack实现队列
class MyQueue
{
public:
private:
	Stack pushst;
	Stack popst;
};
int main()
{
	Stack st1;
	st1.Push(1);
	st1.Push(2);
	// Stack不显式实现拷贝构造，用自动生成的拷贝构造完成浅拷贝
	// 会导致st1和st2里面的_a指针指向同一块资源，析构时会析构两次，程序崩溃
	Stack st2 = st1;
	MyQueue mq1;
	// MyQueue自动生成的拷贝构造，会自动调用Stack拷贝构造完成pushst/popst
	// 的拷贝，只要Stack拷贝构造自己实现了深拷贝，他就没问题
	MyQueue mq2 = mq1;
	return 0;
}







//个人理解总结
//一个类的拷贝分为两种: 浅拷贝 和 深拷贝
//浅拷贝很容易理解,比如日期类Date里面只有_year, _month, _day (均为int)
// 因此我们只需要由一一拷贝至新的对象即可 (一个字节一个字节地拷贝)
// 编译器默认生成的拷贝构造函数也就是浅拷贝,可以完成简单类的拷贝
// 
//但是涉及到数据结构时,例如栈,堆,树等结构,无法用浅拷贝一一拷贝的方式,要用深拷贝
//	1.为什么不能使用浅拷贝?
//		对于引用类型数据,浅拷贝仅仅对指针进行了拷贝,并没有对存储于栈或者堆中的数据进行拷贝
//		因此,如果我们对a2进行修改,由于指向同一块内存,a1也会被修改
//		另外,当两个对象的生命周期结束时,二者会调用析构函数对同一块空间进行释放,导致double free错误
//		(ai补充: 资源所有权不明确:浅拷贝后无法区分哪个对象负责释放内存，破坏 RAII 原则，易引发内存泄漏或访问无效内存)
//	2.如何深拷贝?
//		就举 MyStack类为例
		typedef int MySTDataType;
		class MyStack
		{
		private:
			MySTDataType* _a;
			size_t _capacity;
			size_t _top;
		public:
			MyStack(const MyStack& st)
			{
				// 需要对_a指向资源创建同样大的资源再拷贝值
				_a = (MySTDataType*)malloc(sizeof(MySTDataType) * st._capacity);
				if (nullptr == _a){
					perror("malloc申请空间失败");
					return;
				}
				memcpy(_a, st._a, sizeof(MySTDataType) * st._top);
				_top = st._top;
				_capacity = st._capacity;
			}
		};


//其它注意点:
// 1.如果一个类需要显式定义析构函数,那么它必须显式定义拷贝构造函数
// 		(显式定义说明里面有资源)
//课件:
//如果类里只有像 int、double 这类内置类型，并且没有额外资源（比如 Date），那么编译器默认生成的拷贝构造就足够，不需要自己写。  
//如果类里虽然也是内置类型，但某个指针指向了堆等资源（比如 Stack 的 _a），默认的浅拷贝会导致重复析构，必须自己实现深拷贝。
//如果类里主要是自定义类型成员（比如 MyQueue 里放着 Stack），编译器会自动调用这些成员的拷贝构造，因此 MyQueue 也不用再手写拷贝构造。