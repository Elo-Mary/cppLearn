#include<iostream>
#include<algorithm>
#include<string>
#include<list>
#include<vector>
using namespace std;

void test_list1()
{
	list<int> lt1;
	list<int> lt2(10, 1);
	vector<int> v1 = { 1,2,3 };
	list<int> lt3(v1.begin(), v1.end());
	list<int> lt4 = { 1,2,3,4 };
	int a[] = { 1,20,3,40 };
	list<int> lt5(a, a + 4);//指向数组的指针是一种特殊的迭代器
	//容器的迭代器不一定是指针（参考typeid(std::vector::iterator)）
	sort(a, a + 4);


	// 1、通用的相似的遍历容器的方式，并且封装了容器底层，屏蔽容器结构的差异和底层实现细节
	// 2、通用/复用，实现算法时用迭代器函数模板方法实现，跟底层容器结构解耦
	list<int>::iterator it4 = lt4.begin();
	while (it4 != lt4.end())
	{
		cout << *it4 << " ";
		++it4;
	}
	cout << endl;

	for (auto e : lt4)
	{
		cout << e << " ";
	}
	cout << endl;

	//sort不能排序链表，因为要求是随机迭代器

	//容器的3种类型：
	//单向：只支持++
	//双向：支持++/--
	//随机：支持++/--/+/-
	//都支持的功能：++ / * / !=
	//单向迭代器：单链表/哈希表
	//双向迭代器：红黑树/双向链表
	//随机迭代器：字符串/顺序表/双端队列
	//在要求传双向迭代器的函数中，也可以传随机迭代器，因为随机是一种特殊的双向
}

void test_list2()
{
	list<int> lt1(10, 1);
	lt1.push_back(10);
	lt1.push_front(10);
	for (auto& e : lt1)
		cout << e << " ";
	cout << endl;

	lt1.resize(20, 2);
	for (auto& e : lt1)
		cout << e << " ";
	cout << endl;

	lt1.resize(5, 2);
	for (auto& e : lt1)
		cout << e << " ";
	cout << endl;
}

void test_sort1()
{
	srand(time(0));
	const int N = 1000000;
	list<int> lt1;
	vector<int> v;
	for (int i = 0; i < N; ++i)
	{
		auto e = rand() + i;
		lt1.push_back(e);
		v.push_back(e);
	}
	int begin1 = clock();
	sort(v.begin(), v.end());
	int end1 = clock();

	int begin2 = clock();
	lt1.sort();
	int end2 = clock();
	cout << end1 - begin1 << endl;
	cout << end2 - begin2 << endl;
	//debug下是list快，但是release下vector更快
	//因为vector的sort底层是快排，在debug下要产生大量调试信息，因此显得慢
	//list的底层是归并排序
}

void test_sort2()
{
	srand(time(0));
	const int N = 1000000;
	list<int> lt1;
	list<int> lt2;
	for (int i = 0; i < N; ++i)
	{
		auto e = rand() + i;
		lt1.push_back(e);
		lt2.push_back(e);
	}
	int begin1 = clock();//换成vector来排序
	vector<int> v(lt2.begin(), lt2.end());
	sort(v.begin(), v.end());
	lt2.assign(v.begin(), v.end());
	int end1 = clock();

	int begin2 = clock();
	lt1.sort();
	int end2 = clock();
	cout << end1 - begin1 << endl;
	cout << end2 - begin2 << endl;
	//第一种更快
	//数据量足够大时，拷贝为顺序表排序效率更高
	//在硬件设计层面，list的访问效率比vector低
	//https://coolshell.cn/articles/20793.html#google_vignette
}

// 有序合并两个有序链表
//https://legacy.cplusplus.com/reference/list/list/merge/
// 有序链表去重
//https://legacy.cplusplus.com/reference/list/list/unique/
// 剪切粘贴链表
//https://legacy.cplusplus.com/reference/list/list/splice/

void test_list3()
{
	list<int> l = { 1,2,3,4,5,2,2,2,1 };
	l.remove(2);//会删掉全部的2

	list<int> l1 = { 1,2,3,4,5,6 };
	auto it = find(l1.begin(), l1.end(), 5);
	l1.splice(l1.begin(), l1, it);
	for (auto& e : l1)
		cout << e << " ";
	cout << endl;
}


#include"list.h"
namespace my
{
	template<class T>
	void Print(const list<T>& lt)
	{
		// 类模板未实例化，不能去类模板中找后面的东西
		// 编译器就分不清const_iterator是嵌套内类，还是静态成员变量
		// typename相当于手动告诉编译器，已经确认这里是类型
		// 或者直接使用 auto 代替 typename list<T>::const_iterator
		typename list<T>::const_iterator it = lt.begin();
		while (it != lt.end())
		{
			cout << *it << "  ";
			++it;
		}
		cout << endl;
	}

	void test_my_list1()
	{
		my::list<int> lt1;
		lt1.push_back(1);
		lt1.push_back(2);
		lt1.push_back(3);
		lt1.push_back(4);

		Print(lt1);
		list<int>::iterator it1 = lt1.begin();
		while (it1 != lt1.end())
		{
			*it1 = 1;
			cout << *it1 << "  ";
			++it1;
		}
		cout << endl;
	}

	struct Pos
	{
		int _row;
		int _col;

		Pos(int row = 0, int col = 0)
			:_row(row)
			, _col(col)
		{
		}
	};
	void test_my_list2()
	{
		my::list<Pos> p1;
		p1.push_back({ 1,1 });
		p1.push_back({ 2,2 });
		p1.push_back({ 3,3 });
		p1.push_back({ 4,4 });
		auto it1 = p1.begin();
		while (it1 != p1.end())
		{
			cout << (*it1)._col << "  " << (*it1)._row << endl;
			cout << it1->_col << "  " << it1->_row << endl;//正确调用写法应该是 it1->->_col ，但是编译器为了可读性设定为只要写一个
			//cout << it1.operator->()->_col << "  " << it1.operator->()->_row << endl;
			++it1;
		}
	}

	void test_my_list3()
	{
		my::list<int> lt1;
		lt1.push_back(1);
		lt1.push_back(2);
		lt1.push_back(3);
		lt1.push_back(4);
		lt1.push_front(10);
		lt1.push_front(20);
		lt1.push_front(30);
		Print(lt1);

		lt1.pop_back();
		lt1.pop_back();
		lt1.pop_front();
		Print(lt1);
	}

	void test_my_list4()
	{
		my::list<int> lt1;
		lt1.push_back(1);
		lt1.push_back(2);
		lt1.push_back(3);
		lt1.push_back(4);
		Print(lt1);

		my::list<int> lt2 = lt1;
		Print(lt2);

		my::list<int> lt3 = { 10,20,30 };
		lt1 = lt3;
		Print(lt1);
		Print(lt3);
	}

	void test_my_list5()
	{
		my::list<int> lt1 = { 10,20,30,40 };
		Print(lt1);
		my::list<double> lt2 = { 10.1,20.1,30.1,40.1 };
		Print(lt2);
	}
}

int main()
{
	//test_list3();
	//test_sort2();
	my::test_my_list5();
	return 0;
}
