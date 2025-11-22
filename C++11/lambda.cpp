#include <iostream>
#include <algorithm>
using namespace std;

//https://blog.csdn.net/2401_87290252/article/details/153837324

void test51()
{
	auto add1 = [](int x, int y)->int {return x + y; };
	cout << add1(1, 2) << endl;

	// 1、捕捉为空也不能省略
	// 2、参数为空可以省略
	// 3、返回值可以省略，可以通过返回对象自动推导
	// 4、函数题不能省略
	auto func1 = []
		{
			cout << "hello bit" << endl;
			return 0;
		};


	int a = 0, b = 1;
	auto swap1 = [](int& x, int& y)
		{
			int tmp = x;
			x = y;
			y = tmp;
		};
	swap1(a, b);
	cout << a << ":" << b << endl;
}


//	使用场景

#include <vector>
struct Goods
{
	string _name;
	double _price;
	int _evaluate;
	Goods(const char* str, double price, int evaluate)
		:_name(str)
		, _price(price)
		, _evaluate(evaluate)
	{
	}
};

struct ComparePriceLess
{
	bool operator()(const Goods& gl, const Goods& gr)
	{
		return gl._price < gr._price;
	}
};
struct ComparePriceGreater
{
	bool operator()(const Goods& gl, const Goods& gr)
	{
		return gl._price > gr._price;
	}
};

void test52()
{
	vector<Goods> v = { {"apple",2.1,5},{"banana",3,4},{"orange",2.2,3},{"pear",1.4,2} };

	// 使用仿函数
	sort(v.begin(), v.end(), ComparePriceLess());
	sort(v.begin(), v.end(), ComparePriceGreater());

	// 使用 lambda 表达式
	sort(v.begin(), v.end(), [](const Goods& g1, const Goods& g2) {
		return g1._price < g2._price;
		});
	sort(v.begin(), v.end(), [](const Goods& g1, const Goods& g2) {
		return g1._price > g2._price;
		});
	sort(v.begin(), v.end(), [](const Goods& g1, const Goods& g2) {
		return g1._evaluate < g2._evaluate;
		});
	sort(v.begin(), v.end(), [](const Goods& g1, const Goods& g2) {
		return g1._evaluate > g2._evaluate;
		});
}


//	捕捉列表
// 可以使用：全局变量，lambda局部域对象，捕获对象
int x = 0;
void test53()
{
	int a = 0, b = 1, c = 2, d = 3;
	auto func1 = [a, &b] {
		//a++;	//传值捕获的值默认为const无法修改
		b++;
		//c++;	//没有捕获无法使用
		int ret = a + b + x;
		return ret;
		};
	cout << func1() << endl;

	auto func2 = [=]
		{
			int ret = a + b + c;
			return ret;
		};
	cout << func2() << endl;

	auto func3 = [&]
		{
			a++;
			c++;
			d++;
		};
	func3();


	auto func5 = [=, &a, &b]
		{
			a++;
			b++;
			//c++;
			//d++;
			return a + b + c + d;
		};
	func5();

	// 局部的静态和全局变量不能捕捉，也不需要捕捉
	static int m = 0;
	auto func6 = []
		{
			int ret = x + m;
			return ret;
		};

	// 传值捕捉本质是一种拷贝,并且被const修饰了
	// mutable相当于去掉const属性，可以修改了
	// 但是修改了不会影响外面被捕捉的值，因为是一种拷贝
	auto func7 = [=]()mutable
		{
			a++;
			b++;
			c++;
			d++;
			return a + b + c + d;
		};
}

/*
lambda 的原理和范围for很像，编译后从汇编指令层的角度看，压根就没有 lambda 和范围for
这样的东西。范围for底层是迭代器，而lambda底层是仿函数对象，也就说我们写了一个
lambda 以后，编译器会生成一个对应的仿函数的类。

仿函数的类名是编译按一定规则生成的，保证不同的 lambda 生成的类名不同，lambda参数/返
回类型/函数体就是仿函数operator()的参数/返回类型/函数体， lambda 的捕捉列表本质是生成
的仿函数类的成员变量，也就是说捕捉列表的变量都是 lambda 类构造函数的实参，当然隐式捕
捉，编译器要看使用哪些就传那些对象。
*/
