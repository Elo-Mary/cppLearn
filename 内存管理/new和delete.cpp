#include<iostream>
using namespace std;


void Test()
{
	// 动态申请一个int类型的空间
	int* ptr4 = new int;
	// 动态申请一个int类型的空间并初始化为10
	int* ptr5 = new int(10);

	// 动态申请10个int类型的空间
	int* ptr6 = new int[10];
	int* ptr7 = new int[10] {1, 2, 3};
	delete ptr4;
	delete ptr5;
	delete[] ptr6;
	delete[] ptr7;
}





class A
{
public:
	A(int a = 0)
		: _a(a)
	{
		cout << "A():" << this << endl;
	}
	~A()
	{
		cout << "~A():" << this << endl;
	}
private:
	int _a;
};
int main()
{
	// new/delete 和 malloc/free最大区别是 new/delete对于【自定义类型】除了开空间, 还会调用构造函数和析构函数
	A* p1 = (A*)malloc(sizeof(A));
	A* p2 = new A(1);
	free(p1); p1 = NULL;
	delete p2; p2 = nullptr;

	// 内置类型是几乎是一样的
	int* p3 = (int*)malloc(sizeof(int)); // C
	int* p4 = new int;
	free(p3);
	delete p4;

	A* p5 = (A*)malloc(sizeof(A) * 10);
	A* p6 = new A[10];
	free(p5);
	delete[] p6;

	//初始化
	A a1(1), a2(2), a3(3);
	A* p7 = new A[3]{ a1,a2,a3 };
	A* p8 = new A[3]{ 1,2,3 };//隐式类型转换
	delete[] p7;


	return 0;
}


//malloc / free和new / delete的共同点是：都是从堆上申请空间，并且需要用户手动释放。不同的地
//方是：
//1. malloc和free是函数，new和delete是操作符
//2. malloc申请的空间不会初始化，new可以初始化
//3. malloc申请空间时，需要手动计算空间大小并传递，new只需在其后跟上空间的类型即可，
//	 如果是多个对象，[]中指定对象个数即可
//4. malloc的返回值为void*, 在使用时必须强转，new不需要，因为new后跟的是空间的类型
//5. malloc申请空间失败时，返回的是NULL，因此使用时必须判空，new不需要，但是new需
//	 要捕获异常
//6. 申请自定义类型对象时，malloc / free只会开辟空间，不会调用构造函数与析构函数，而new
//	 在申请空间后会调用构造函数完成对象的初始化，delete在释放空间前会调用析构函数完成
//	 空间中资源的清理释放

