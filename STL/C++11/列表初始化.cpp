#include<iostream>
#include<vector>
#include<string>
#include<map>
using namespace std;

struct Point
{
	int _x;
	int _y;
};
class Date
{
public:
	Date(int year = 1, int month = 1, int day = 1)
		:_year(year)
		, _month(month)
		, _day(day)
	{
		cout << "Date(int year, int month, int day)" << endl;
	}
	Date(const Date& d)
		:_year(d._year)
		, _month(d._month)
		, _day(d._day)
	{
		cout << "Date(const Date& d)" << endl;
	}
private:
	int _year;
	int _month;
	int _day;
};


// 一切皆可用列表初始化，且可以不加=
void test11()
{
	// C++98支持的
	int a1[] = { 1, 2, 3, 4, 5 };
	int a2[5] = { 0 };
	Point p = { 1, 2 };


	// C++11支持的
	// 内置类型支持
	int x1 = { 2 };

	// 自定义类型支持
	// 这里本质是用{ 2025, 1, 1}构造一个Date临时对象
	// 临时对象再去拷贝构造d1，编译器优化后合二为一变成{ 2025, 1, 1}直接构造初始化d1
	// 运行一下，我们可以验证上面的理论，发现是没有调用拷贝构造的
	Date d1 = { 2025, 1, 1 };
	// 这里d2引用的是{ 2024, 7, 25 }构造的临时对象
	const Date& d2 = { 2024, 7, 25 };// c++11支持多参数构造的隐式类型转换

	// 需要注意的是C++98支持单参数时类型转换，也可以不用{}
	Date d3 = { 2025 };
	Date d4 = 2025;

	// 可以省略掉=
	Point p1{ 1, 2 };
	int x2{ 2 };
	Date d6{ 2024, 7, 25 };
	const Date& d7{ 2024, 7, 25 };

	// 不支持，只有{}初始化，才能省略=
	// Date d8 2025;

	vector<Date> v;
	v.push_back(d1);
	v.push_back(Date(2025, 1, 1));
	// 比起有名对象和匿名对象传参，这里{}更有性价比
	v.push_back({ 2025, 1, 1 });



	// 要和initializer_list做区分
	Date d8 = { 2025,11,2 };	//本质是调用3个参数构造
	vector<int> v1 = { 1,2,3,4,5 };	//vector没有多参数构造，本质是调用initializer_list的构造
	v1 = { 1,2,3 };	//相当于清空之后重新插入


	auto il = { 1,2,3,4,5,6,7,8,9, };
	cout << sizeof(il) << endl;
	cout << typeid(il).name() << endl;

	// 双层初始化
	map<string, string> dict = { {"sort", "排序"}, {"string", "字符串"} };
}

void test12()
{
	string s1("1111");
	string s2 = "1111";
	string s3 = { "1111" };
	string s4{ "1111" };

	string s5(10, 'x');
	string s6{ 10,'x' };

	//无参构造
	string s7{};
	int i{};
	char c{};
}
string func0()
{
	return {}; //空参构造
}