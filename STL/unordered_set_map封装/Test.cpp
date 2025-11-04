#include <iostream>
#include "UnorderedSet.h"
#include "UnorderedMap.h"

void Func(const my::unordered_set<int>& s)
{
	for (auto& e : s)
	{
		std::cout << e << " ";
	}
	std::cout << std::endl;
}

void test_u_set()
{
	my::unordered_set<int> s1;
	s1.insert(45);
	s1.insert(5);
	s1.insert(13);
	s1.insert(45);
	for (auto& e : s1)
	{
		std::cout << e << " ";
	}
	std::cout << std::endl;
	Func(s1);
}

void test_u_map()
{
	my::unordered_map<std::string, std::string> dict;
	dict.insert({ "insert","²åÈë" });
	dict.insert({ "sort","ÅÅĞò" });
	dict.insert({ "test","²âÊÔ" });
	dict["string"] = "×Ö·û´®";
	dict["nullptr"];
	for (auto& [k, v] : dict)
	{
		std::cout << k << ":" << v << std::endl;
	}
	std::cout << std::endl;
}

int main()
{
	test_u_set();
	test_u_map();
	return 0;
}