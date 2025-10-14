#include "string.h"
using namespace std;

namespace my
{
	void test_string1()
	{
		string s1;
		cout << s1.c_str() << endl;

		string s2("hello world");
		cout << s2.c_str() << endl;

		for (size_t i = 0; i < s2.size(); ++i)
		{
			++s2[i];
		}

		for (auto ch : s2)
		{
			cout << ch;
		}
		cout << endl;

		string::iterator it1 = s2.begin();
		while (it1 != s2.end())
		{
			cout << *it1 << ' ';
			++it1;
		}
		cout << endl;

		const string s3("hello world");
		string::const_iterator it3 = s3.begin();
		while (it3 != s3.end())
		{
			//*it3 = 6;
			cout << *it3 << ' ';
			++it3;
		}
		cout << endl;
	}

	void test_string2()
	{
		string s1("hello wrold");
		s1.push_back('x');
		cout << s1.c_str() << endl;

		s1.append(" hello cpp");
		cout << s1.c_str() << endl;

		s1 += '6';
		s1 += "yyyy";
		cout << s1.c_str() << endl << endl;

		string s2("hello world");
		s2 += '\0';
		s2 += '\0';
		s2 += '!';
		cout << s2 << endl;
		cout << s2.c_str() << endl;

		s2 += "zzzzzzzzzzzzzzzzzzzzzzzzzzzz";
		cout << s2 << endl;
		cout << s2.c_str() << endl;
	}

	void test_string3()
	{
		string s1("hello world");
		s1.insert(0, 'x');
		cout << s1 << endl;

		s1.insert(0, "666");
		cout << s1 << endl;
		s1.insert(s1.size(), "222");
		cout << s1 << endl << endl;

		string s2("hello world");
		s2.erase(7);
		cout << s2 << endl;

		string s3("hello world");
		s3.erase(7,100);
		cout << s3 << endl;

		string s4("hello world");
		s4.erase(7, 3);
		cout << s4 << endl;

		s4.pop_back();
		s4.pop_back();
		s4.pop_back();
		s4.pop_back();
		cout << s4 << endl;

		//string s5;
		//s5.pop_back();
	}

	void split_url(const string& url)
	{
		size_t i1 = url.find(':');
		if (i1 != string::npos)
		{
			cout << url.substr(0, i1) << endl;
		}
		size_t i2 = i1 + 3;
		size_t i3 = url.find('/', i2);
		if (i3 != string::npos)
		{
			cout << url.substr(i2, i3 - i2) << endl;
			cout << url.substr(i3 + 1) << endl;
		}
	}

	void test_string4()
	{
		string url1 = "https://legacy.cplusplus.com/reference/string/string/substr/";
		split_url(url1);
	}

	void test_string5()
	{
		string s1("hello"), s2("hello");
		string s3("hellox"), s4("hello");
		string s5("hello"), s6("hellox");
		cout << (s1 < s2) << endl;
		cout << (s3 < s4) << endl;
		cout << (s5 < s6) << endl;
	}

	void test_string6()
	{
		string s1("hello"), s2("hello");
		cout << s1 << ' ' << s2 << endl;
		cin >> s1 >> s2;
		cout << s1 << ' ' << s2 << endl;

		getline(cin, s1);
		cout << s1 << endl;
		getline(cin, s1, '!');
		cout << s1 << endl;
	}

	void test_string7()
	{
		string s1("hello"), s2("hello");
		string s3(s1);
		cout << s1 << endl;
		cout << s3 << endl;

		s2 = s3;
		cout << s2 << endl;
	}

	void test_string8()
	{
		string s1("hello"), s2("hello");
		swap(s1, s2);
		//谨慎调用std里的swap，可以完成交换，但是会涉及多次拷贝构造
		s1.swap(s2);
	}
}

//int main()
//{
//	my::test_string8();
//
//	//cout << typeid(my::string::iterator).name() << endl;	//char *
//	//cout << typeid(std::string::iterator).name() << endl;	//class std::_String_iterator<class std::_String_val<struct std::_Simple_types<char> > >
//
//	return 0;
//}
