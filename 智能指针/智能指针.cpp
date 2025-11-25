#include <iostream>
using namespace std;

// 在异常那节课中，不难发现，异常处理中内存管理这一步非常麻烦
// 例如有两个new语句，它们在下面执行过程中如果抛出异常，那么就需要考虑两次释放，防止内存泄露
// 但是因为new语句也会抛出异常，因此我们需要将两个new语句也放在try中
// 因为抛出异常的那个new没有正确开辟空间，因此我们需要知道是哪个new抛出了异常
// 这就导致两个new语句要单独放在两个try中，这样写出来的代码臃肿且不优雅

/*
RAII是Resource Acquisition Is Initialization的缩写，他是一种管理资源的类的设计思想，本质是
一种利用对象生命周期来管理获取到的动态资源，避免资源泄漏，这里的资源可以是内存、文件指
针、网络连接、互斥锁等等。RAII在获取资源时把资源委托给一个对象，接着控制对资源的访问，
资源在对象的生命周期内始终保持有效，最后在对象析构的时候释放资源，这样保障了资源的正常
释放，避免资源泄漏问题。

智能指针类除了满足RAII的设计思路，还要方便资源的访问，所以智能指针类还会想迭代器类一
样，重载 operator* / operator-> / operator[] 等运算符，方便访问资源。
*/

template<class T>
class SmartPtr
{
public:
	// RAII
	SmartPtr(T* ptr)
		:_ptr(ptr)
	{
	}
	~SmartPtr()
	{
		cout << "delete[] " << _ptr << endl;
		delete[] _ptr;
	}
	// 重载运算符，模拟指针的行为，方便访问资源
	T& operator*()
	{
		return *_ptr;
	}
	T* operator->()
	{
		return _ptr;
	}
	T& operator[](size_t i)
	{
		return _ptr[i];
	}
private:
	T* _ptr;
};

double Divide(int a, int b)
{
	// 当b == 0时抛出异常
	if (b == 0)
	{
		throw "Divide by zero condition!";
	}
	else
	{
		return (double)a / (double)b;
	}
}
void Func()
{
	// 这里使用RAII的智能指针类管理new出来的数组以后，程序简单多了
	SmartPtr<int> sp1 = new int[10];
	SmartPtr<int> sp2 = new int[10];

	int len, time;
	cin >> len >> time;
	cout << Divide(len, time) << endl;
}

void test11()
{
	//int* p1 = new int[10];
	//SmartPtr<int> sp1(p1);
	SmartPtr<int> sp1 = new int[10];
}

// 智能指针相当于利用了栈销毁前会释放所有资源的特点
// 将开辟空间的指针绑定到一个类对象中，并在该类的析构函数中写上对该空间的delete
// 这样在抛出异常时，栈会一层层销毁直到catch，而那些开辟的空间也随之销毁

//int main()
//{
//	test11();
//	return 0;
//}