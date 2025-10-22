#include<iostream>
#include<algorithm>
#include<set>
using namespace std;

//https://legacy.cplusplus.com/reference/set/

void test_set()
{
	set<int> s = { 5,1,3,5,84,2,6,4,8,9,10 };
	set<int>::iterator it = s.begin();
	while (it != s.end())
	{
		//*it = 1; //普通迭代器也不支持修改
		cout << *it << " ";
		++it;
	}
	cout << endl;
	// 排序+去重

	s.insert(60);
	s.erase(6);
	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;

	auto ret1 = s.find(3);
	if (ret1 != s.end())
		cout << "find it" << endl;
	else
		cout << "not find" << endl;
	auto ret2 = find(s.begin(), s.end(), 3);
	if (ret2 != s.end())
		cout << "find it" << endl;
	else
		cout << "not find" << endl;
	// set和算法库提供的两个find不一样
	// set自带的find效率很高，效率为logN
	// 算法库的的find是泛型算法，遍历迭代器区间，效率为N


	// 单纯想判断有没有直接使用count，返回一个元素的个数
	if (s.count(2))
		cout << "find it" << endl;
	else
		cout << "not find" << endl;


	// lower/upper_bound
	auto it1 = s.lower_bound(3);//大于等于3
	auto it2 = s.upper_bound(9);//大于9的值
	s.erase(it1, it2);
	// lower/upper_bound的设计刚好符合erase的左闭右开形式
}

void test_multiset()
{
	multiset<int> s = { 5,1,1,3,5,84,2,6,4,14,4,4,8,9,10 };
	//中序，排序
	multiset<int>::iterator it = s.begin();
	while (it != s.end())
	{
		//*it = 1; //普通迭代器也不支持修改
		cout << *it << " ";
		++it;
	}
	cout << endl;

	// 大部分接口与set一样

	// erase会把所有相同的值都删掉
	cout << s.erase(5) << endl;//返回删除了多少个值
	// 想要指定删除某一个，要传迭代器进行删除

	// find返回中序遍历的第一个找到的值
	// 验证：
	int x;
	cin >> x;
	auto pos = s.find(x);
	while (pos != s.end() && *pos == x)//打印所有相等的值
	{
		cout << *pos << " ";
		++pos;
	}
	cout << endl;
}

//int main()
//{
//	//test_set();
//	test_multiset();
//	return 0;
//}

//https://leetcode.cn/problems/intersection-of-two-arrays/
//https://leetcode.cn/problems/linked-list-cycle-ii/