#define _CRT_SECURE_NO_WARNINGS 1

#include<iostream>
using namespace std;


//函数返回值可以是一个引用, 可以通过返回的引用修改对象的成员变量
//class MyClass
//{
//private:
//    int myInt;
//public:
//    MyClass() : myInt(0) {}
//    int& getInt() { 
//        return myInt; 
//    }
//};
//
//int main()
//{
//    MyClass obj;
//    obj.getInt() = 10; // 通过引用返回的成员函数，直接修改了对象的成员变量
//    return 0;
//}




//const引用 

//int main()
//{
//	int x = 0;
//	int& r1 = x;
//
//	const int y = 1;
//	//int& r2 = y;		//导致了访问权限放大
//	const int& r2 = y;
//
//	//但是权限可以缩小
//	int z = 1;
//	const int& r3 = z;
//	int const& r4 = z;//引用和指针不一样,const写在前后都一样
//
//	const int a = 1;
//	const int* p1 = &a;
//	//int* p2 = p1;			//权限放大了,无法修改
//	int r5 = r4;			//但是引用这里不涉及权限放大,可以使用
//
//	return 0;
//}

//int main()
//{
//	int x = 1;
//	const int y = 2;
//
//	//引用可以给各种数据起别名
//	const int& r1 = x;		//变量
//	const int& r2 = y;		//常变量
//	const int& r3 = 10;		//常量
//	const int& r4 = x * 10;	//临时变量
//
//	double d = 1.1;
//	int r5 = d;
//	//c++类型转换时会产生临时对象,d先给临时对象,再把临时对象给r5
//	//int& r5 = d;			//因为产生了临时对象,所以这样做就放大了权限
//	const int& r6 = d;		//正确写法
//
//	return 0;
//}

//void fun(const int& x)//函数传参数加上const可以接收更多类型的转换
//{
//	;
//}
//int main() 
//{
//	int a = 1;
//	double b = 1.1;
//	fun(a);
//	fun(b);
//	fun(a * 10);
//	fun(10);
//	return 0;
//}


//引用与指针的关系
//语法概念上引用是一个变量的取别名不开空间，指针是存储一个变量地址，要开空间。
//引用在定义时必须初始化，指针建议初始化，但是语法上不是必须的。
//引用在初始化时引用一个对象后，就不能再引用其他对象；而指针可以在不断地改变指向对象。
//引用可以直接访问指向对象，指针需要解引用才是访问指向对象。
//sizeof中含义不同，引用结果为引用类型的大小，但指针始终是地址空间所占字节个数(32位平台下占4个字节，64位下是8byte)
//指针很容易出现空指针和野指针的问题，引用很少出现，引用使用起来相对更安全一些

//二者底层的区别
//int main()
//{
//	int x = 1;
//	int& r1 = x;
//	r1 += 1;
//
//	int* ptr = &x;
//	*ptr += 1;
//
//	return 0;
//}
//转到汇编代码后,可以发现引用就是用指针实现的