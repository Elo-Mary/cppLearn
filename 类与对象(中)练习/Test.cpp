#include"Date.h"
#include<iostream>
using namespace std;

void test()
{
	Date d1(2025, 4, 26);
	Date d2(2005, 4, 26);
	cout << d1 - d2 << endl;

	Date d3(2025, 8, 7);
	Date d4(2025, 1, 1);
	cout << d3 - d4 << endl;
}

void test2()
{
	Date d1(2025, 8, 7);
	Date d2(2024, 6, 7);
	//d1.operator<<(cout);
	//d1 << cout; //注释写法应当这样写,因为二元运算符的左侧参数默认为第1个参数,右侧为第2个参数
	
	//正确写法
	cout << d1;
	operator<<(cout, d1);

	cin >> d1 >> d2;
	cout << d1 << d2;
}


int main()
{
	//test();
	test2();
	return 0;
}

