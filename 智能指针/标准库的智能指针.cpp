#define _CRT_SECURE_NO_WARNINGS 1
#include <iostream>
#include <memory>
using namespace std;

// https://legacy.cplusplus.com/reference/memory/

struct Date
{
	int _year;
	int _month;
	int _day;
	Date(int year = 1, int month = 1, int day = 1)
		:_year(year)
		, _month(month)
		, _day(day)
	{
	}
	~Date()
	{
		cout << "~Date()" << endl;
	}
};

void test21()
{
	auto_ptr<Date> ap1(new Date);

	// 拷贝时，管理权限转移，被拷贝对象ap1悬空
	auto_ptr<Date> ap2(ap1);	//此时ap1已经不能使用了
	// 空指针访问，ap1对象已经悬空
	//ap1->_year++;


	// unique_ptr禁止拷贝，但是可以移动
	unique_ptr<Date> up1(new Date);
	// 不支持拷贝
	//unique_ptr<Date> up2(up1);
	// 支持移动，但是移动后up1也悬空，所以使用移动要谨慎
	unique_ptr<Date> up3(move(up1));


	// shared_ptr支持拷贝和移动
	shared_ptr<Date> sp1(new Date);
	// 支持拷贝
	shared_ptr<Date> sp2(sp1);
	shared_ptr<Date> sp3(sp2);

	// 底层利用引用计数实现
	cout << sp1.use_count() << endl;
	sp1->_year++;
	cout << sp1->_year << endl;
	cout << sp2->_year << endl;
	cout << sp3->_year << endl;

	// 支持移动，但是移动后sp1也悬空，所以使用移动要谨慎
	shared_ptr<Date> sp4(move(sp1));

	// 可以类型转换为布尔值
	if (!sp1)
		cout << "sp1 空" << endl;
	if (sp2.operator bool())
		cout << "sp2 非空" << endl;

	sp2.reset();	//sp2不再管理，手动释放（但是此时sp3还在管理）
	cout << sp1.use_count() << endl;


	// https://legacy.cplusplus.com/reference/memory/shared_ptr/owner_before/
	int* p = new int(10);

	std::shared_ptr<int> a(new int(20));
	std::shared_ptr<int> b(a, p);  // alias constructor

	std::cout << "comparing a and b...\n" << std::boolalpha;
	std::cout << "value-based: " << (!(a < b) && !(b < a)) << '\n';
	std::cout << "owner-based: " << (!a.owner_before(b) && !b.owner_before(a)) << '\n';

	delete p;
}
// 日常使用 unique_ptr 和 shared_ptr


// 定制删除器
template<class T>
class DeleteArray
{
public:
	void operator()(T* ptr)
	{
		delete[] ptr;
	}
};

class Fclose
{
public:
	void operator()(FILE* ptr)
	{
		cout << "fclose:" << ptr << endl;
		fclose(ptr);
	}
};

void test22()
{
	// 数组版本
	unique_ptr<Date[]> up1(new Date[10]);
	shared_ptr<Date[]> sp1(new Date[10]);

	// 定制删除器
	shared_ptr<Date> sp2(new Date[10], DeleteArray<Date>()); //传入定制删除器
	shared_ptr<Date> sp3(new Date[10], [](Date* ptr) {delete[] ptr; }); //使用lambda删除器
	unique_ptr<Date, DeleteArray<Date>> up2(new Date[5]);
	//unique_ptr<Date, decltype([](Date* ptr) {delete[] ptr; })> up3(new Date[5]); //C++20
	auto del = [](Date* ptr) {delete[] ptr; };
	unique_ptr<Date, decltype(del)> up3(new Date[5], del);

	// 使用文件
	shared_ptr<FILE> sp5(fopen("Test.cpp", "r"), Fclose());
	shared_ptr<FILE> sp6(fopen("Test.cpp", "r"), [](FILE* ptr) {
		cout << "fclose:" << ptr << endl;
		fclose(ptr);
		});

	shared_ptr<Date> sp10(new Date(2025, 11, 23));
	//shared_ptr<Date> sp11 = make_shared<Date>(2025, 11, 23);
	auto sp11 = make_shared<Date>(2025, 11, 23);

	// 不支持隐式类型转换
	//shared_ptr<Date> sp12 = new Date;
}

//int main()
//{
//	test21();
//	return 0;
//}