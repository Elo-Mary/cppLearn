#include<iostream>
using namespace std;
#include"Func.h"

//template<class T>
//void FuncT(const T& x)
//{
//	cout << "void FuncT(const T& x)" << endl;
//}

void FuncF()
{
	cout << "void FuncF()" << endl;
}

//显示实例化
//template
//void FuncT(const int& x);
//template
//void FuncT(const double& x);
//（可以但不好用）
// 因此建议声明与定义放在同一个文件


//template<class T>
//void Stack<T>::Push(const T& x)
//{
//	cout << "void Push(const T& x)" << endl;
//}
//链接错误