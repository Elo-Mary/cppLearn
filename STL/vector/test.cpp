#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
#include<initializer_list>
#include "vector.h";
using namespace std;

void test_vector0()
{
	vector<int> v1;
	v1.push_back(1);
	v1.push_back(2);
	v1.push_back(3);
	v1.push_back(4);

	vector<int> v2(10, 1);//用10个1初始化

	vector<int> v3(v1.begin(), v1.end());//迭代器初始化

	vector<int>::iterator it = v3.begin();
	while (it != v3.end())
	{
		cout << *it << ' ';
		++it;
	}
	cout << endl;

	//观察capacity变化
	vector<int> v4;
	size_t old = v4.capacity();
	cout << old << endl;
	for (size_t i = 0; i < 100; ++i)
	{
		v4.push_back(i);
		if (v4.capacity() != old)
		{
			old = v4.capacity();
			cout << old << endl;
		}
	}

	v4.insert(v4.begin() + 3, 6666);
	auto it2 = find(v4.begin(), v4.end(), 5);
	if (it2 != v4.end())
		v4.insert(it2, 1000);
	for (auto e : v4)
	{
		cout << e << ' ';
	}
	cout << endl;

	v4.erase(v4.begin());
	for (auto e : v4)
	{
		cout << e << ' ';
	}
	cout << endl;
}

void test_vector1()
{
	vector<string> v1;
	v1.push_back("zhangsan");//单参数隐式类型转换
	for (const auto& e : v1) //防止拷贝构造，使用auto&，同时使用const防止修改
	{
		cout << e << ' ';
	}
	cout << endl;


	//c++11
	//struct myclass {
	//	myclass(int, int);
	//	myclass(initializer_list<int>);
	//};
	//myclass foo{ 10,20 };  // calls initializer_list ctor
	//myclass bar(10, 20);  // calls first constructor 
	auto i1 = { 10,20,30 };
	cout << typeid(i1).name() << endl;//class std::initializer_list<int>
	for (auto e : i1)
	{
		cout << e << ' ';
	}
	cout << endl;

	//正是因为有了initializer_list这个类，因此vector支持如下的初始化
	//vector(initializer_list<value_type> il, const allocator_type & alloc = allocator_type());
	vector<int> v2({ 10,20,30 });
	vector<int> v3 = { 10,20,30 };//使用等于号可以触发编译器优化
}

class A
{
public:
	A(int a1, int a2)
		:_a1(a1)
		, _a2(a2)
	{
		cout << "A(int a1,int a2)" << endl;
	}

	A(const A& aa)
		:_a1(aa._a1)
		, _a2(aa._a2)
	{
		cout << "A(const A& aa)" << endl;
	}

	int _a1;
	int _a2;
};

void test_vector2()
{
	vector<int> v1 = { 10,20,30 };
	v1.push_back(1);
	v1.emplace_back(1);
	//这种单纯的使用场景，效率没有太大的区别
	//但是存储自定义类型时
	vector<A> v2;
	A aa(1, 2);
	v2.push_back(aa);
	v2.push_back(A(2, 2));//匿名对象
	v2.push_back({ 3,3 });//隐式类型转换

	cout << "*****************************" << endl;

	v2.emplace_back(aa);
	v2.emplace_back(A(2, 2));
	//v2.emplace_back({ 3,3 });//emplace_back不支持第三种写法
	v2.emplace_back(3, 3);//但是支持模板可变参数，这样效率更高
	//（此处可以逐过程调试进行构造次数查看）
	//总结：
	//如果是平台情况，使用push_back即可
	//如果涉及插入一个带参数的自定义类型，使用emplace_back效率更高
	//因为他可以直接使用参数构造对象，省去了拷贝构造的步骤

	vector<A>::iterator it2 = v2.begin();
	while (it2 != v2.end())
	{
		//cout << (*it2)._a1 << ' ' << (*it2)._a2 << endl;
		cout << it2->_a1 << "  " << it2->_a2 << endl;
		++it2;
	}
	cout << endl;
	//C++11
	for (auto& e : v2)//范围for
	{
		cout << e._a1 << "  " << e._a2 << endl;
	}
	//C++17
	for (auto& [x, y] : v2)//结构化绑定（涉及拷贝构造，加上&可以解决）
	{
		cout << x << "  " << y << endl;
	}
}

template<class Container>//泛型 函数模板
void Print(const Container& con)
{
	for (auto& e : con)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_my_vector1()
{
	my::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(4);
	v.push_back(5);

	for (size_t i = 0; i < v.size(); i++)
	{
		cout << v[i] << ' ';
	}
	cout << endl;

	Print(v);

	cout << typeid(std::vector<int>::iterator).name() << endl;
	cout << typeid(my::vector<int>::iterator).name() << endl;
}

void test_my_vector2()
{
	my::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);

	Print(v);

	v.pop_back();
	Print(v);
	v.pop_back();
	Print(v);
	v.pop_back();
	Print(v);
}

void test_my_vector3()
{
	my::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(4);
	Print(v);

	v.insert(v.begin() + 1, 111);
	Print(v);

	int x;
	cin >> x;
	auto it = find(v.begin(), v.end(), x);
	if (it != v.end())
	{
		v.insert(it, x * 10);
		//*it = 666; //不正常
		//这里的it已经迭代器失效
		//如果insert函数里面涉及扩容，那么这里的it会失效
		//因此不能继续使用
	}
	Print(v);
}

void test_my_vector4()
{
	my::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(4);
	Print(v);

	int x;
	cin >> x;
	auto it = find(v.begin(), v.end(), x);
	if (it != v.end()) {
		v.erase(it);//迭代器也会失效，参考test_with_my_vector4()函数
	}
	Print(v);
}

void test_with_my_vector4()
{
	std::vector<int> v;
	//my::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(3);
	v.push_back(4);
	v.push_back(4);
	v.push_back(5);

	//下面这段代码，在Linux环境gcc运行时异常运行，vs直接报错
	//因为不同平台对迭代器失效进行不同程度的检查，vs更严格
	//auto it = v.begin();
	//while (it != v.end())
	//{
	//	if (*it % 2 == 0)
	//		v.erase(it);//只要迭代器使用了，就迭代器失效，无法继续使用
	//	++it;
	//}
	auto it = v.begin();
	while (it != v.end())
	{
		if (*it % 2 == 0)
			it = v.erase(it);//重新赋值，防止迭代器失效
		else
			++it;
	}
	Print(v);
}

void test_my_vector5()
{
	my::vector<int> v;
	v.push_back(1);
	v.push_back(2);
	v.push_back(3);
	v.push_back(4);
	Print(v);

	v.resize(7);
	Print(v);
	v.resize(3);
	Print(v);
}

void test_my_vector6()
{
	my::vector<int> v1;
	v1.push_back(1);
	v1.push_back(2);
	v1.push_back(3);
	v1.push_back(4);
	Print(v1);

	my::vector<int> v2(v1);
	Print(v2);

	my::vector<int> v3 = { 1,2,3 };
	Print(v3);

	my::vector<int> v4(v1.begin() + 1, v1.end() - 1);
	Print(v4);

	string s1("1234");
	my::vector<int> v5(s1.begin() + 1, s1.end() - 1);
	Print(v5);

	my::vector<int> v6(10, 1);
	Print(v6);

	//my::vector<size_t> v7(10, 1);
	//Print(v7);

	v1 = v6;
	Print(v1);
}

void test_my_vector7()
{
	my::vector<string> v1;
	v1.push_back("1111111111111111");
	v1.push_back("1111111111111111");
	v1.push_back("1111111111111111");
	v1.push_back("1111111111111111");
	v1.push_back("1111111111111111");
	Print(v1);
}

int main()
{
	//test_vector2();
	test_my_vector7();
	//test_with_my_vector4();

	return 0;
}
