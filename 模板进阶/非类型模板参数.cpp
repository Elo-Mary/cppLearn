#include<iostream>
#include<array>
#include<string>
#include<algorithm>
#include<vector>
using namespace std;

//#define N 10
//template<class T>
//class Stack
//{
//private:
//	T _a[N];
//	int _top;
//	int _capacity;
//};
//
//int main()
//{
//	Stack<int> s1;
//	Stack<int> s2;
//	return 0;
//}
// c语言的静态栈通过define一个值来实现控制空间大小，虽然有一定灵活性
// 但是无法满足一个场景：
// 我需要一个10空间的静态Stack和一个1000空间的静态Stack


// 使用非类型模板参数
template<class T = int, size_t N = 100>
class Stack
{
private:
	T _a[N];
	int _top;
	int _capacity;
};
void test1()
{
	Stack<int, 10> s1;
	Stack<int, 1000> s2;
	// s1和s2不是同一个类型！只是同一个模板！
	// 最后会实例化为两个类


	//int x; cin >> x;
	//Stack<int, x> st;
	// 只能传常量，不能传变量

	Stack<int> s3;
	Stack<> s4;
	// 使用缺省值
}


// 模板目前只能使用整型
//template<class T, double x>  //报错
//（C++20后可以使用浮点）

// 非类型模板参数在array中使用
void test2()
{
	array<int, 10> a1;  // 不会初始化
	a1[0] = 1;
	a1[9] = 9;
	for (auto& e : a1)
		cout << e << " ";
	cout << endl;

	// 与原生数组的不同点：对下标进行检查
	//a1[10] = 10; //会报错
	//cout << a1[10] << endl; //会报错
	// 越界写入和越界读取都会报错
	// C语言检查的本质：转换为指针访问
	// a1[2]  =>  a1 + 2
	// C++访问的本质：函数调用
	// 可以在函数调用中进行检查

	a1.fill(1);
	// 用fill函数填充数组

	array<array<int, 5>, 10> arr;
	// 不支持变长数组
	// vs一直不支持使用
	// gcc clang支持
}

int main()
{
	test1();

	return 0;
}
