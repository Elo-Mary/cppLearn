#include <iostream>
#include <string>
#include "Map.h"
#include "Set.h"

void test1()
{
	my::set<int> s;
	s.insert(4);
	s.insert(2);
	s.insert(1);
	s.insert(12);
	s.insert(22);
	s.insert(2223);
	s.insert(-2);
	s.insert(0);
	my::set<int>::iterator it = s.begin();
	while (it != s.end())
	{
		std::cout << *it << " ";
		++it;
	}
	std::cout << std::endl;
}

void test2()
{
	my::map<std::string, std::string> dict;
	dict.insert({ "sort", "ÅÅĞò" });
	dict.insert({ "left", "×ó±ß" });
	dict.insert({ "right", "ÓÒ±ß" });
	dict["left"] = "×ó±ß£¬Ê£Óà";
	dict["insert"] = "²åÈë";
	dict["string"];
	my::map<std::string, std::string>::iterator it = dict.begin();
	while (it != dict.end())
	{
		// ²»ÄÜĞŞ¸Äfirst£¬¿ÉÒÔĞŞ¸Äsecond
		//it->first += 'x';
		it->second += 'x';
		std::cout << it->first << ":" << it->second << std::endl;
		++it;
	}
	std::cout << std::endl;
}

int main()
{
	test2();
	return 0;
}