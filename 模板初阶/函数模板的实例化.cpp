#include<iostream>
using namespace std;

template<class T>
T Add(const T& left, const T& right)
{
	return left + right;
}
int main()
{
	int a1 = 10, a2 = 20;
	double d1 = 10.0, d2 = 20.0;

	//隐式实例化 (实参类型推演模板参数)
	Add(a1, a2);
	Add(d1, d2);
	//Add(a1, d1);
	/*
	该语句不能通过编译，因为在编译期间，当编译器看到该实例化时，需要推演其实参类型
	通过实参a1将T推演为int，通过实参d1将T推演为double类型，但模板参数列表中只有
	一个T，
	编译器无法确定此处到底该将T确定为int 或者 double类型而报错
	注意：在模板中，编译器一般不会进行类型转换操作，因为一旦转化出问题，编译器就需要
	背黑锅
	*/
	// 此时有两种处理方式：1. 用户自己来强制转化 2. 使用显式实例化
	Add(a1, (int)d1);
	Add((double)a1, d1);

	//显示实例化 (显示指定模板参数)
	Add<int>(a1, a2);
	Add<int>(a1, d2);
	Add<double>(a1, d2);

	return 0;
}


//或者直接从模板解决问题
template<class T1, class T2>
void func(const T1& a, const T2& b)
{
}






// 模板参数的匹配原则

/*
1. 一个非模板函数可以和一个同名的函数模板同时存在，而且该函数模板还可以被实例化为这
   个非模板函数
*/

// 专门处理int的加法函数
int Add1(int left, int right)
{
	return left + right;
}
// 通用加法函数
template<class T>
T Add1(T left, T right)
{
	return left + right + 10;
}

void Test()
{
	Add1(1, 2); // 与非模板函数匹配，编译器不需要特化
	Add1(1.1, 2.2); //与模板不匹配, 编译器特化
	Add1<int>(1, 2); // 强制调用编译器特化的Add1版本
}

