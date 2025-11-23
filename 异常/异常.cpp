#include <iostream>
#include <string>
using namespace std;

/*
程序出现问题时,我们通过抛出(throw)一个对象来引发一个异常,该对象的类型以及当前的调用
链决定了应该由哪个catch的处理代码来处理该异常。

被选中的处理代码是调用链中与该对象类型匹配且离抛出异常位置最近的那一个。根据抛出对象的
类型和内容,程序的抛出异常部分告知异常处理部分到底发生了什么错误。

当throw执行时,throw后面的语句将不再被执行。程序的执行从throw位置跳到与之匹配的catch
模块,catch可能是同一函数中的一个局部的catch,也可能是调用链中另一个函数中的catch,控
制权从throw位置转移到了catch位置。这里还有两个重要的含义:1、沿着调用链的函数可能提早
退出。2、一旦程序开始执行异常处理程序,沿着调用链创建的对象都将销毁。

抛出异常对象后,会生成一个异常对象的拷贝,因为抛出的异常对象可能是一个局部对象,所以会
生成一个拷贝对象,这个拷贝的对象会在catch子句后销毁。(这里的处理类似于函数的传值返
回)
*/


// 栈展开
/*
抛出异常后,程序暂停当前函数的执行,开始寻找与之匹配的catch子句,首先检查throw本身是否
在try块内部,如果在则查找匹配的catch语句,如果有匹配的,则跳到catch的地方进行处理。

如果当前函数中没有try/catch子句,或者有try/catch子句但是类型不匹配,则退出当前函数,继续
在外层调用函数链中查找,上述查找的catch过程被称为栈展开。

如果到达main函数,依旧没有找到匹配的catch子句,程序会调用标准库的terminate函数终止程序。
如果找到匹配的catch子句处理后,catch子句代码会继续执行。
*/
// 简单来说就是一直找到第一个匹配自己类型的catch，找不到就异常终止

//double Divide(int a, int b)
//{
//	try
//	{
//		// 当b == 0时抛出异常
//		if (b == 0)
//		{
//			string s("Divide by zero condition!");
//			throw s; //抛出的是s的拷贝（c++11优化为右值，因此不用担心效率问题）
//		}
//		else
//		{
//			return ((double)a / (double)b);
//		}
//	}
//	catch (int errid)
//	{
//		cout << errid << endl;
//	}
//	return 0;
//}
//void Func()
//{
//	int len, time;
//	cin >> len >> time;
//	try
//	{
//		cout << Divide(len, time) << endl;
//	}
//	catch (const char* errmsg)
//	{
//		cout << errmsg << endl;
//	}
//	cout << __FUNCTION__ << ":" << __LINE__ << "行执行" << endl;
//}
//void test11()
//{
//	try
//	{
//		Func();
//	}
//	catch (const string& errmsg)
//	{
//		cout << errmsg << endl;
//	}
//}
// 发生异常可能会导致函数提早退出


/*
一般情况下抛出对象和catch是类型完全匹配的,如果有多个类型匹配的,就选择离他位置更近的那个。

但是也有一些例外,允许从非常量向常量的类型转换,也就是权限缩小;
允许数组转换成指向数组元素类型的指针,函数被转换成指向函数的指针;
允许从派生类向基类类型的转换,这个点非常实用,实际中继承体系基本都是用这个方式设计的。

如果到main函数,异常仍旧没有被匹配就会终止程序,不是发生严重错误的情况下,我们是不期望
程序终止的,所以一般main函数中最后都会使用catch( ... ),它可以捕获任意类型的异常,但是是
不知道异常错误是什么。
*/

//int main()
//{
//	test11();
//	return 0;
//}