#include <iostream>
#include <unordered_set>
#include <string>
#include <unordered_map>
#include <set>

void test_u_set_map()
{
	std::unordered_set<int> s1 = { 2,3,5,7,6,2 };
	s1.insert(45);
	std::unordered_set<int>::iterator it1 = s1.begin();
	while (it1 != s1.end())
	{
		std::cout << *it1 << " ";
		++it1;
	}
	std::cout << std::endl;

	std::unordered_map<std::string, std::string> dict;
	dict.insert({ "insert","插入" });
	dict.insert({ "sort","排序" });
	dict.insert({ "test","测试" });
	for (auto& [k, v] : dict)
	{
		std::cout << k << ":" << v << std::endl;
	}
	std::cout << std::endl;


	//https://legacy.cplusplus.com/reference/unordered_set/unordered_set/

	std::cout << dict.bucket_count() << std::endl; //查看哈希表有多少个桶
	std::cout << dict.max_bucket_count() << std::endl;
	std::cout << dict.bucket_size(1) << std::endl; //查看某一个序号的桶有几个数据
	std::cout << dict.bucket("test") << std::endl; //查找指定数据在哪个桶

	std::cout << dict.load_factor() << std::endl; //查看当前负载因子
	std::cout << dict.max_load_factor() << std::endl; //查看最大负载因子

	//dict.reserve(100); //手动强制扩容，与负载因子有关，如果传入小值则无效
	//dict.rehash(100); //不考虑负载因子，传入小值可能有影响也可能无影响，该接口意义不如reserve
	// 上面两个接口的具体差异需查看文档
}

int test_op()
{
	const size_t N = 1000000;
	std::unordered_set<int> us;
	std::set<int> s;
	std::vector<int> v;
	v.reserve(N);
	srand(time(0));
	for (size_t i = 0; i < N; ++i)
	{
		//v.push_back(rand()); // N比较大时，重复值比较多
		v.push_back(rand() + i); // 重复值相对少
		//v.push_back(i); // 没有重复，有序
	}
	size_t begin1 = clock();
	for (auto e : v)
	{
		s.insert(e);
	}
	size_t end1 = clock();
	std::cout << "set insert:" << end1 - begin1 << std::endl;
	size_t begin2 = clock();
	us.reserve(N);
	for (auto e : v)
	{
		us.insert(e);
	}
	size_t end2 = clock();
	std::cout << "unordered_set insert:" << end2 - begin2 << std::endl;
	int m1 = 0;
	size_t begin3 = clock();
	for (auto e : v)
	{
		auto ret = s.find(e);
		if (ret != s.end())
		{
			++m1;
		}
	}
	size_t end3 = clock();
	std::cout << "set find:" << end3 - begin3 << "->" << m1 << std::endl;
	int m2 = 0;
	size_t begin4 = clock();
	for (auto e : v)
	{
		auto ret = us.find(e);
		if (ret != us.end())
		{
			++m2;
		}
	}
	size_t end4 = clock();
	std::cout << "unorered_set find:" << end4 - begin4 << "->" << m2 << std::endl;
	std::cout << "插入数据个数：" << s.size() << std::endl;
	std::cout << "插入数据个数：" << us.size() << std::endl << std::endl;
	size_t begin5 = clock();
	for (auto e : v)
	{
		s.erase(e);
	}
	size_t end5 = clock();
	std::cout << "set erase:" << end5 - begin5 << std::endl;
	size_t begin6 = clock();
	for (auto e : v)
	{
		us.erase(e);
	}
	size_t end6 = clock();
	std::cout << "unordered_set erase:" << end6 - begin6 << std::endl << std::endl;
	return 0;
}

#include "HashTable.h"

int main()
{
	test_u_set_map();
	//test_op();
	//hash_bucket::TestHT2();
	return 0;
}