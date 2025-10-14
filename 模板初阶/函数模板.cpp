#include<iostream>
using namespace std;

//函数模板
//针对任意类型的对象交换
template<class T>
//template<typename T, class C>//可以用typename,可以有多个参数
void Swap(T& left,T& right) 
{
	T temp = left;
	left = right;
	right = temp;
}

int main()
{
	int a = 1, b = 2;
	char c = 'c', d = 'd';
	Swap(a, b);
	Swap(c, d);
	//这两个调用的不是同一个函数
	return 0;
}
/*
函数模板是一个蓝图，它本身并不是函数，是编译器用使用方式产生特定具体类型函数的模具。
所以其实模板就是将本来应该我们做的重复的事情交给了编译器

在编译器编译阶段，对于模板函数的使用，编译器需要根据传入的实参类型来推演生成对应
类型的函数以供调用。比如：当用double类型使用函数模板时，编译器通过对实参类型的推演，
将T确定为double类型，然后产生一份专门处理double类型的代码，对于字符类型也是如此
*/
