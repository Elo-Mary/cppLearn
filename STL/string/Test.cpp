#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

//https://legacy.cplusplus.com/reference/string/string/?kw=string

//int main()
//{
//	char str1[] = "你好";//一个中文字符占两个字节
//	str1[3]++;//逐过程调试查看文字变化
//	str1[3]++;
//	str1[3]++;
//
//	return 0;
//}


//底层可以这样简单理解
//class String
//{
//private:
//	char* _str;
//	size_t _size;
//	size_t _capacity;
//};



void test_string1()
{
	string s1;
	string s2("hello,world");
	string s3(s2);//拷贝控制
	string s4(s2, 1, 5);//从第一个字符开始拷贝5个字符
	string s41(s2, 1);//第3个参数可以缺省，则默认拷贝到 npos 位置(结束位置)
	string s42(s2, 1, 60);//第三个参数过大时也是拷贝到结尾
	const char* str = "hello world";
	string s5(str, 4);
	string s6(10, '#');//用10个'#'符号初始化

	cout << s1 << endl;
	cout << s2 << endl;
	cout << s3 << endl;
	cout << s4 << endl;
	cout << s5 << endl;
	cout << s6 << endl;

	s1 = "xxx";
}

void test_string2()
{
	//遍历string
	string s1("hello world");
	const string s2("hello world");


	//--1.使用 下标+[] 访问
	s1[0]++;		// s1.operator[](0)++;
	//s2[0]++;
	cout << s1 << endl;
	for (size_t i = 0; i < s1.size(); ++i)
		s1[i]++;
	cout << s1 << endl;


	//--2.迭代器（所有容器的主流遍历/修改方式）
	string::iterator it1 = s1.begin();//可暂时理解为指针
	while (it1 != s1.end())
	{
		(*it1)--;
		++it1;
	}
	cout << s1 << endl;

	reverse(s1.begin(), s1.end());
	cout << s1 << endl;
	//迭代器的意义：
	//1.可以用类似的方式遍历/修改容器
	//2.算法脱离具体底层结构，和底层结构解耦，算法独立模板实现针对多个容器处理


	//--3.范围for  (c++11)
	auto x = 10;
	int& z = x;
	auto m1 = z;//auto推导的类型仍是int，不是int&
	auto& m2 = z;//成功改为int引用

	auto p1 = &x;
	auto* p2 = &x;//两个写法都是指针

	//范围for
	//自动取容器数据赋值
	//自动判断结束
	//自动迭代
	//本质上底层也会替换成迭代器，auto e = *迭代器
	for (auto e : s1)
	{
		cout << e << ' ';
	}
	cout << endl;
	//如果需要修改内部的值
	for (auto& e : s1)
	{
		e--;
	}

	int arr[] = { 1,2,3,4,5 };
	for (auto e : arr)
	{
		cout << e << ' ';
	}
	cout << endl;
}

void test_string3()
{
	string s1("123456");
	const string s2("hello world");
	//const iterator   修饰本身不能修改，实践中没法使用（类似于无法修改指向的指针）
	//const_iterator   修饰迭代器指向的数据无法修改
	string::iterator it1 = s1.begin();//普通string对象返回普通迭代器
	while (it1 != s1.end())
	{
		(*it1)--;
		++it1;
	}
	cout << s1 << endl;

	string::const_iterator it2 = s2.begin();//返回的是const_iterator
	while (it2 != s2.end())
	{
		//(*it2)--;//指向的内容无法被修改
		++it2;
	}
	cout << s2 << endl;


	string::reverse_iterator it3 = s1.rbegin();//最后一个字符，相当于 .end()-1
	while (it3 != s1.rend())//第一个字符的前一个位置，相当于 .begin()-1
	{
		(*it3)--;
		++it3;
	}
	cout << s1 << endl;

	string::const_reverse_iterator it4 = s2.rbegin();
	while (it4 != s2.rend())
	{
		//(*it4)--;//指向的内容无法被修改
		++it4;
	}
	cout << s2 << endl;
}

void MyTest01()
{
	string s1("12345678");
	string::reverse_iterator rit1 = s1.rbegin();
	string::iterator it2 = s1.begin();
	//while (it2 < rit1)	//不能混用
	//{ }
}

void test_string4()
{
	string s1("123456");
	cout << s1.max_size() << endl;	//没意义的接口，和实际不符，仅理论大小

	cout << s1.size() << endl;
	cout << s1.capacity() << endl;//二者均不包含\0

	string s2;
	size_t old = s2.capacity();
	cout << "capacity: " << old << endl;
	for (size_t i = 0; i < 100; i++)
	{
		s2.push_back('x');
		if (s2.capacity() != old)
		{
			cout << s2.capacity() << endl;
			old = s2.capacity();
		}
	}
	//除了第一次，其它都是扩容1.5倍

	s2.clear();//情空字符串
	cout << s2 << endl;
	cout << "size: " << s2.size() << endl;
	cout << "capacity: " << s2.capacity() << endl;
	s2.shrink_to_fit();
	cout << "size: " << s2.size() << endl;
	cout << "capacity: " << s2.capacity() << endl;
	//缩容的代价很大，通过异地缩容进行实现：
	//要先开辟一块新空间，然后拷贝原数据，然后释放原空间，最后修改空间指向
	//典型的以时间换空间
	//此请求不具有约束力，容器实现可以自由优化，并保留字符串的容量大于其大小

	bool b1 = s1.empty();//判断是否为空
}

void test_string5()
{
	string s1("123456");
	cout << "size: " << s1.size() << endl;
	cout << "capacity: " << s1.capacity() << endl;

	//扩容
	s1.reserve(100);	//主动设置容量为100
	cout << "size: " << s1.size() << endl;
	cout << "capacity: " << s1.capacity() << endl;
	//该接口也不具有强制性，平台可能会开辟大于n个的空间
	// 具体开辟多少依然由平台决定，vs2022扩容至111

	//缩容（不靠谱）
	s1.reserve(20);
	cout << "size: " << s1.size() << endl;
	cout << "capacity: " << s1.capacity() << endl;
	//如果 n < capacity ，它被视为一个非约束性的请求来缩小字符串容量：
	// 容器实现可以自由优化，并保留字符串的容量大于 n

	cout << endl;


	string s2("123456");
	s2.resize(20, 'x');
	cout << s2 << endl;
	cout << "size: " << s2.size() << endl;
	cout << "capacity: " << s2.capacity() << endl;

	s2.resize(7);
	cout << s2 << endl;
	cout << "size: " << s2.size() << endl;
	cout << "capacity: " << s2.capacity() << endl;
}

void test_string6()
{
	string s1("123456");
	//s1[8]++;		//越界必会报错，因为本质上是函数调用
	cout << s1[5] << endl;
	cout << s1.at(5) << endl;
	//二者都是用来访问特定位置的数据
	//不同点：
	//[]在越界时使用assert断言报错
	//.at()越界时会抛出 out_of_range 异常
	s1.at(15) = 1;

	cout << s1.front() << endl;
	cout << s1.back() << endl;
}

void test_string7()
{
	string s1("hello world");
	//s1.push_back('6');
	//s1.append("hello cpp");
	//s1.append(10, 'x');
	s1 += '6';
	s1 += "hello cpp";
	cout << s1 << endl;

	s1.assign(10, 'n');
	cout << s1 << endl;

	//insert谨慎使用，因为底层涉及数据移动，时间复杂度O(N) = n
	s1.insert(0, "000");
	cout << s1 << endl;
	s1.insert(0, 1, '!');
	cout << s1 << endl;
	s1.insert(s1.begin(), '*');
	cout << s1 << endl;

	//erase谨慎使用，因为底层涉及数据移动，时间复杂度O(N) = n
	string s2("hello world");
	s2.erase(5, 1);//第5个位置删1个
	cout << s2 << endl;
	s2.erase(5);//删到末尾
	cout << s2 << endl;

	string s3("hello world");
	s3.replace(5, 1, "#");
	cout << s3 << endl;
	s3.replace(1, 3, "#");//效率低
	cout << s3 << endl;


	//将空格替换为%%
	string s5("  hello world hello cpp");
	size_t pos = s5.find(' ');
	while (pos != string::npos)
	{
		s5.replace(pos, 1, "%%");
		pos = s5.find(' ', pos);
	}
	cout << s5 << endl;
	//上面这种写法效率很低，因为涉及数据移动
	string s6;
	s6.reserve(s5.size());
	for (auto ch : s5)
	{
		if (ch == ' ')
			s6 += "%%";
		else
			s6 += ch;
	}
	cout << s6 << endl;
	//空间换时间
}

void test_string8()
{
	string filename("test.cpp");
	FILE* fout = fopen(filename.c_str(), "r");
	//fopen接口参数一定是char*，要用.c_str()进行转换为c字符串
	if (fout == nullptr) {
		cout << "fopen error" << endl;
		return;
	}
	char ch = fgetc(fout);
	while (ch != EOF) {
		cout << ch;
		ch = fgetc(fout);
	}
}

string findSuffix(const string& filename)
{
	size_t i = filename.rfind('.');
	if (i != string::npos)
		return filename.substr(i);
	else
		return string();//匿名对象，可以触发编译器优化
	//return "";//隐式类型转换
}

vector<string> split_url(const string& url)
{
	vector<string> ret;
	size_t i1 = url.find(':');
	if (i1 != string::npos)
	{
		ret.push_back(url.substr(0, i1));
	}
	size_t i2 = i1 + 3;
	size_t i3 = url.find('/', i2);
	if (i3 != string::npos)
	{
		ret.push_back(url.substr(i2, i3 - i2));
		ret.push_back(url.substr(i3 + 1));
	}
	return ret;
}

void test_string9()
{
	string filename1("test.cpp");
	string s1 = filename1.substr(filename1.find('.'));
	cout << s1 << endl;

	string filename2("test.cpp.tar");
	string s2 = findSuffix(filename2);
	cout << s2 << endl;

	string url1 = "https://legacy.cplusplus.com/reference/string/string/substr/";
	vector<string> ret = split_url(url1);
	//string ip = dns_request(ret[1].c_str());
}

void test_string10()
{
	std::string str("Please, replace the vowels in this sentence by asterisks.");
	std::size_t found = str.find_first_of("aeiou");//找其中任意一个字符，而不是字符串
	while (found != std::string::npos)
	{
		str[found] = '*';
		found = str.find_first_of("aeiou", found + 1);
	}
	std::cout << str << '\n';
}

//int main()
//{
//	//try
//	//{
//	//	test_string6();
//	//}
//	//catch (const exception& e)
//	//{
//	//	cout << e.what() << endl;
//	//}
//	test_string10();
//
//	return 0;
//}

int main()
{
	std::string s1("111111");
	std::string s2("1111111111111111111111");
	cout << sizeof(s1) << endl;
	cout << sizeof(s2) << endl;
	//算出来是一样大的，因为两个对象都只有指针，存储的数据在堆上
}
