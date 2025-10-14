//用static修饰的成员变量，称之为静态成员变量，静态成员变量一定要在类外进行初始化。
//静态成员变量为所有类对象所共享，不属于某个具体的对象，不存在于对象中，存放在静态区。
//用static修饰的成员函数，称之为静态成员函数，静态成员函数没有this指针。
//静态成员函数中可以访问其他的静态成员，但是不能访问非静态的，因为没有this指针。
//非静态的成员函数，可以访问任意的静态成员变量和静态成员函数。
//突破类域就可以访问静态成员，可以通过类名::静态成员 或者 对象.静态成员 来访问静态成员变量和静态成员函数。
//静态成员也是类的成员，受public、protected、private 访问限定符的限制。
//静态成员变量不能在声明位置给缺省值初始化，因为缺省值是个构造函数初始化列表的，静态成员变量不属于某个对象，不走构造函数初始化列表。


// 实现一个类，计算程序中创建出了多少个类对象？
#include<iostream>
using namespace std;
class A
{
public:
	A()
	{
		++_scount;
	}
	A(const A& t)
	{
		++_scount;
	}
	~A()
	{
		--_scount;
	}
	static int GetACount()
	{
		return _scount;
	}
private:
	// 类里面声明
	static int _scount;//不能给缺省值,因为在对象初始化时不走初始化列表
};
// 类外面初始化
int A::_scount = 0;




//练习题
//https://www.nowcoder.com/practice/7a0da8fc483247ff8800059e12d7caf1
class Sum {
public:
	Sum() {
		_const += _now;
		_now++;
	}
	static int GetConst() {
		return _const;
	}
private:
	static int _now;
	static int _const;
};
int Sum::_now = 1;
int Sum::_const = 0;
class Solution {
public:
	int Sum_Solution(int n) {
		//Sum arr[n]; //这里用了变长数组,vs不支持
		Sum* arr = new Sum[n];
		return Sum::GetConst();
	}
};

