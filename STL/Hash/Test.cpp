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
	//test_u_set_map();
	//test_op();
	hash_bucket::TestHT2();
	return 0;
}