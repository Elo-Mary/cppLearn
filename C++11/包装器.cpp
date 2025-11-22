#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

#include<functional>
int f(int a, int b)
{
	return a + b;
}
struct Functor
{
public:
	int operator() (int a, int b)
	{
		return a + b;
	}
};
class Plus
{
public:
	Plus(int n = 10)
		:_n(n)
	{
	}
	static int plusi(int a, int b)
	{
		return a + b;
	}
	double plusd(double a, double b)
	{
		return (a + b) * _n;
	}
private:
	int _n;
};

void test61()
{
	// 包装各种可调用对象
	function<int(int, int)> f1 = f;
	function<int(int, int)> f2 = Functor();
	function<int(int, int)> f3 = [](int a, int b) {return a + b; };
	cout << f1(1, 1) << endl;
	cout << f2(1, 1) << endl;
	cout << f3(1, 1) << endl;

	vector<function<int(int, int)>> vf = { f,Functor(),[](int a, int b) {return a + b; } };
	for (auto& f : vf)
	{
		cout << f(1, 1) << endl;
	}

	// 包装静态成员函数
	// 成员函数要 指定类域并且前面加& 才能获取地址
	function<int(int, int)> f4 = &Plus::plusi;
	cout << f4(1, 1) << endl;

	// 包装普通成员函数
	// 普通成员函数还有一个隐含的this指针参数，所以绑定时传对象或者对象的指针过去都可以
	function<double(Plus*, double, double)> f5 = &Plus::plusd;
	Plus pd;
	cout << f5(&pd, 1.1, 1.1) << endl;

	function<double(Plus, double, double)> f6 = &Plus::plusd;
	//function<double(const Plus&, double, double)> f6 = &Plus::plusd;   //要求被包装函数是const函数
	cout << f6(Plus(), 1.1, 1.1) << endl;
	cout << f6(pd, 1.1, 1.1) << endl;

	function<double(Plus&&, double, double)> f7 = &Plus::plusd;
	cout << f7(move(pd), 1.1, 1.1) << endl;
	cout << f7(Plus(), 1.1, 1.1) << endl;
}


// bind

/*
bind 是一个函数模板,它也是一个可调用对象的包装器,可以把他看做一个函数适配器,对接收
的fn可调用对象进行处理后返回一个可调用对象。bind 可以用来调整参数个数和参数顺序。
bind 也在<functional>这个头文件中。

调用bind的一般形式:auto newCallable = bind(callable,arg_list);其中
newCallable本身是一个可调用对象,arg_list是一个逗号分隔的参数列表,对应给定的callable的
参数。当我们调用newCallable时,newCallable会调用callable,并传给它arg_list中的参数。

arg_list中的参数可能包含形如_n的名字,其中n是一个整数,这些参数是占位符,表示
newCallable的参数,它们占据了传递给newCallable的参数的位置。数值n表示生成的可调用对象
中参数的位置 :_ 1为newCallable的第一个参数,_2为第二个参数,以此类推。_1/_2/_3 .... 这些占
位符放到placeholders的一个命名空间中。
*/

using placeholders::_1;//占位符
using placeholders::_2;
using placeholders::_3;

int Sub(int a, int b)
{
	return (a - b) * 10;
}
int SubX(int a, int b, int c)
{
	return (a - b - c) * 10;
}

void test62()
{
	cout << Sub(10, 5) << endl;
	auto newSub = bind(Sub, _2, _1);  //_1永远代表传入的第一个参数，这样写会使下一行的5传给a，10给b
	cout << newSub(10, 5) << endl;
	//调整位置不常用，了解即可

	// 调整参数个数
	auto newSub2 = bind(Sub, _1, 10);  //将第二个参数固定为10
	cout << newSub2(20) << endl;
	auto newSub3 = bind(Sub, 20, _1);  //将第二个参数固定为10
	cout << newSub2(10) << endl;


	auto newSub4 = bind(SubX, 5, _1, _2);
	cout << newSub4(10, 20) << endl;
	auto newSub5 = bind(SubX, _1, 5, _2);
	cout << newSub5(10, 20) << endl;
	auto newSub6 = bind(SubX, _1, _2, 5);
	cout << newSub6(10, 20) << endl;


	// 在前面的代码中，我们每次使用都需要传入对象
	function<double(Plus&&, double, double)> f7 = &Plus::plusd;
	Plus pd;
	cout << f7(move(pd), 1.1, 1.1) << endl;
	//将成员函数对象进行绑死，就不需要每次都传递了
	auto f8 = bind(&Plus::plusd, Plus(), _1, _2);
	cout << f8(1.1, 2.2) << endl;
}

void test63()
{
	// 计算复利的lambda
	auto func1 = [](double rate, double money, int year)->double {
		double ret = money;
		for (int i = 0; i < year; i++)
		{
			ret += ret * rate;
		}
		return ret - money;
		};
	// 绑死一些参数，实现出支持不同年利率，不同金额和不同年份计算出复利的结算利息
	function<double(double)> func3_1_5 = bind(func1, 0.015, _1, 3);
	function<double(double)> func5_1_5 = bind(func1, 0.015, _1, 5);
	function<double(double)> func10_2_5 = bind(func1, 0.025, _1, 10);
	function<double(double)> func20_3_5 = bind(func1, 0.035, _1, 30);
	cout << func3_1_5(1000000) << endl;
	cout << func5_1_5(1000000) << endl;
	cout << func10_2_5(1000000) << endl;
	cout << func20_3_5(1000000) << endl;
}

int main()
{
	test63();
	return 0;
}