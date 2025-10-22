#include<iostream>
#include<string>
#include<map>
using namespace std;

//https://legacy.cplusplus.com/reference/map/

// 底层是pair
// https://legacy.cplusplus.com/reference/utility/pair/
// map支持修改value数据，不支持修改key数据

void test_map()
{
	pair<string, string> kv1("sort", "排序");
	//pair<string, string> kv2("left", "左");
	//pair<string, string> kv3 = { "right", "右" };
	//map<string, string> dict = { kv1,kv2,kv3 };
	map<string, string> dict = { {"sort", "排序"},{"left", "左"},{"right", "右"} };

	dict.insert(kv1);
	dict.insert(make_pair("const", "常量"));
	dict.insert(pair<string, string>("string", "字符串"));
	dict.insert({ "char","字符" });

	map<string, string>::iterator it = dict.begin();
	while (it != dict.end())
	{
		// key不能修改，value可以修改
		//it->first += 'x';
		it->second += 'x';

		cout << it.operator->()->first << ":" << it->second << endl;
		++it;
	}
	cout << endl;

	//for (auto& e : dict)
	//{
	//	cout << e.first << ":" << e.second << endl;
	//}
	//cout << endl;

	// 结构化绑定 C++17
	auto [x, y] = kv1;//拷贝型
	auto& [x1, y1] = kv1;//引用型
	x1 += 'kk';
	x += 'yy';
	cout << x << "   " << x1 << endl;
	for (auto& [k, v] : dict)
	{
		cout << k << ":" << v << endl;
	}
	cout << endl;
}

void test_map2()
{
	string arr[] = { "苹果", "西瓜", "苹果", "西瓜", "苹果", "苹果", "西瓜", "苹果", "香蕉", "苹果", "香蕉" };
	map<string, int> m;
	for (auto& e : arr)
	{
		++m[e];
	}
	for (auto& [s, i] : m)
		cout << s << ":" << i << endl;
	cout << endl;
	// 为什么map可以通过[]来实现"有时修改，无时插入"的功能
	// https://legacy.cplusplus.com/reference/map/map/operator[]/
	// 底层是通过调用insert来实现的
	// (*((this->insert(make_pair(k,mapped_type()))).first)).second
	// 实际上，insert的返回值是一个pair<>
	// pair<iterator,bool> insert (const value_type& val);
	// pair的第一个参数返回插入位置或已存在元素的位置的迭代器，第二个返回值返回是否插入成功
	// 相当于insert也充当了查找的功能

	m["set"];		//插入一个key，value使用类型默认构造
	m["set"] = 3;	//修改value;
	m["begin"] = 6;	//插入并提供初始值
	cout << m["set"] << endl;
}

void test_multimap()
{
	multimap<string, string> dict = { {"sort", "排序"},{"left", "左"},{"right", "右"} };
	dict.insert(make_pair("const", "常量"));
	dict.insert(pair<string, string>("string", "字符串"));
	dict.insert({ "char","字符" });
	dict.insert({ "string","xxx" });
}

int main()
{
	//test_map2();
	test_multimap();
	return 0;
}