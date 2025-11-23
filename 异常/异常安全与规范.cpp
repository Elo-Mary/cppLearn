#include <iostream>
#include <string>
using namespace std;

/*
异常抛出后，后面的代码就不再执行，前面申请了资源(内存、锁等)，后面进行释放，但是中间可
能会抛异常就会导致资源没有释放，这里由于异常就引发了资源泄漏，产生安全性的问题。中间我
们需要捕获异常，释放资源后面再重新抛出，当然后面智能指针章节讲的RAII方式解决这种问题是
更好的。

其次析构函数中，如果抛出异常也要谨慎处理，比如析构函数要释放10个资源，释放到第5个时抛
出异常，则也需要捕获处理，否则后面的5个资源就没释放，也资源泄漏了。《Effctive C++》第8
个条款也专门讲了这个问题，别让异常逃离析构函数
*/

double Divide(int a, int b)
{
	// 当b == 0时抛出异常
	if (b == 0)
	{
		throw "Division by zero condition!";
	}
	return (double)a / (double)b;
}
void Func()
{
	// 这里可以看到如果发生除0错误抛出异常，另外下面的array没有得到释放。
	// 所以这里捕获异常后并不处理异常，异常还是交给外层处理，这里捕获了再
	// 重新抛出去。
	int* array = new int[10];
	try
	{
		int len, time;
		cin >> len >> time;
		cout << Divide(len, time) << endl;
	}
	catch (...)
	{
		// 捕获异常释放内存
		cout << "delete []" << array << endl;
		delete[] array;
		throw; // 异常重新抛出，捕获到什么抛出什么
	}
	cout << "delete []" << array << endl;
	delete[] array;
}
void test41()
{
	try
	{
		Func();
	}
	catch (const char* errmsg)
	{
		cout << errmsg << endl;
	}
	catch (const exception& e)
	{
		cout << e.what() << endl;
	}
	catch (...)
	{
		cout << "Unkown Exception" << endl;
	}
}



/*
对于用户和编译器而言，预先知道某个程序会不会抛出异常大有裨益，知道某个函数是否会抛出异
常有助于简化调用函数的代码。

C++98中函数参数列表的后面接throw()，表示函数不抛异常，函数参数列表的后面接throw(类型1,
类型2...)表示可能会抛出多种类型的异常，可能会抛出的类型用逗号分割。

C++98的方式这种方式过于复杂，实践中并不好用，C++11中进行了简化，函数参数列表后面加
noexcept表示不会抛出异常，啥都不加表示可能会抛出异常。

编译器并不会在编译时检查noexcept，也就是说如果一个函数用noexcept修饰了，但是同时又包
含了throw语句或者调用的函数可能会抛出异常，编译器还是会顺利编译通过的(有些编译器可能会
报个警告)。但是一个声明了noexcept的函数抛出了异常，程序会调用 terminate 终止程序。

noexcept(expression)还可以作为一个运算符去检测一个表达式是否会抛出异常，可能会则返回
false，不会就返回true。
*/

void test42()
{
	try
	{
		int len, time;
		cin >> len >> time;
		cout << Divide(len, time) << endl;
	}
	catch (const char* errmsg)
	{
		cout << errmsg << endl;
	}
	catch (...)
	{
		cout << "Unkown Exception" << endl;
	}
	int i = 0;

	//不会真的执行，在编译时进行检查
	cout << noexcept(Divide(1, 2)) << endl;
	cout << noexcept(Divide(1, 0)) << endl;
	cout << noexcept(++i) << endl;
	string str = "xxx";
	cout << noexcept(str += 'x') << endl;
	cout << noexcept(str.size()) << endl;
	cout << str << endl;
}



/*
  标准库的异常
https://legacy.cplusplus.com/reference/exception/exception/

C++标准库也定义了一套自己的一套异常继承体系库，基类是exception，所以我们日常写程序，需
要在主函数捕获exception即可，要获取异常信息，调用what函数，what是一个虚函数，派生类可
以重写。
*/



int main()
{
	test42();
	return 0;
}