#include<iostream>
#include<algorithm>
#include<string>
using namespace std;

//class Person
//{
//public:
//	string _name; // 姓名
//};
//
//class Student : public Person
//{
//protected:
//	int _num; //学号
//};
//
//class Teacher : public Person
//{
//protected:
//	int _id; // 职工编号
//};
//
//class Assistant : public Student, public Teacher
//{
//protected:
//	string _majorCourse; // 主修课程
//};
//
//int main()
//{
//	Assistant a;
//	//a._name = "peter";
//	// 编译报错：error C2385: 对“_name”的访问不明确
//	a.Student::_name = "xxx";
//	a.Teacher::_name = "yyy";
//	// 显式指定访问哪个基类的成员可以解决二义性问题，但是数据冗余问题无法解决
//	return 0;
//}

// C++多继承的问题：
// 数据冗余，二义性

/*
很多人说C++语法复杂，其实多继承就是一个体现。
有了多继承，就存在菱形继承，有了菱形继承就有菱形虚拟继承，
底层实现就很复杂，性能也会有一些损失，所以最好不要设计出菱形继承。
多继承可以认为是C++的缺陷之一，后来的一些编程语言都没有多继承，如Java。
*/


// 如果能解决数据冗余的问题，就能一并解决二义性


// 虚继承
//class Person
//{
//public:
//	string _name; // 姓名
//};
//
//// 使用虚继承Person类
//class Student : virtual public Person
//{
//protected:
//	int _num; //学号
//};
//
//// 使用虚继承Person类
//class Teacher : virtual public Person
//{
//protected:
//	int _id; // 职工编号
//};
//
//// 教授助理
//class Assistant : public Student, public Teacher
//{
//protected:
//	string _majorCourse; // 主修课程
//};
//
//int main()
//{
//	// 使用虚继承，可以解决数据冗余和二义性
//	Assistant a;
//	a._name = "peter";
//	return 0;
//}

// 在多继承时，在Assistant类中，包含Student和Teacher两个类，
// 在这两个类中，分别各有一个Person，相当于有两个Person
// 
// 在虚继承时，在Assistant类中，Person类会被单独拿出来，
// 不再作为Stu和Tea的一部分，因此解决了数据冗余的问题
// (此时的Person一般放在Assistant类空间开头或结尾的区域，vs放在结尾)
// 
// 在vs监视窗口中，会看到Stu和Tea两个类里面还有Per，这是因为vs对此做了特殊处理
// 里面的Per可以理解为外面真实地址的引用
// 
// 如果Stu和Tea里面不包含Per的内容，那么他们如何使用Per的数据呢？
// 这一点cpp没有强制规定如何实现
// 常见实现方案为在两个类中保存一个偏移量，使得两个类可以找到Per的数据存储位置
//


class Person
{
public:
	Person(const char* name)
		:_name(name)
	{
	}
	string _name; // 姓名
};

class Student : virtual public Person
{
public:
	Student(const char* name, int num)
		:Person(name)
		, _num(num)
	{
	}
protected:
	int _num; //学号
};

class Teacher : virtual public Person
{
public:
	Teacher(const char* name, int id)
		:Person(name)
		, _id(id)
	{
	}
protected:
	int _id; // 职工编号
};

// 菱形继承
class Assistant : public Student, public Teacher
{
public:
	Assistant(const char* name1, const char* name2, const char* name3)
		:Person(name3)
		, Student(name1, 1)
		, Teacher(name2, 2)
	{
		// 这里编译器进行了特殊处理：
		// 因为构造函数要求先构造父类载构造子类，父类初始化调用父类构造函数
		// 但是这里有一个问题，Person类已经不再Stu和Tea两个类中，而是单独拿出来，
		// 如果不进行特殊处理，Person类会被初始化两次
		// 因此编译器进行了特殊处理：
		// 调用Stu和Tea初始化时，不再调用Per的构造方法
		// 因此必须手写先调用Per，然后再构造Stu与Tea(此时不会再次初始化Per)
	}
protected:
	string _majorCourse; // 主修课程
};

//int main()
//{
//	// 思考一下这里a对象中_name是"张三", "李四", "王五"中的哪一个？
//	Assistant a("张三", "李四", "王五");
//	cout << a._name << endl;
//	// 答案是王五
//	// 因为编译器的特殊处理，调用Stu和Tea时不会再调用Per的构造方法
//	// 因此"王五"初始化后，另外两个参数没有传入Person的构造中
//	return 0;
//}


// 多继承中指针偏移问题？下面说法正确的是( )
// A：p1 == p2 == p3          B：p1  < p2  < p3
// C：p1 == p3 != p2          D：p1 != p2 != p3
class Base1 { public: int _b1; };
class Base2 { public: int _b2; };
class Derive : public Base1, public Base2 { public: int _d; };
int main()
{
	Derive d;
	Base1* p1 = &d;
	Base2* p2 = &d;
	Derive* p3 = &d;
	return 0;
}
// 答案是C
// 在一个多继承的对象的内存分布中，其内存的分布为：
// 先继承的在前面，后继承的在后面
// 因此d的内存分布为：
// [[Base1][Base2][Derive]]
// 其中[Derive]这块是保存自己的成员，另外两块保存对应的父类成员
// 其中，如果是基类的指针，他们会指向保存自己对应的部分；
// 如果是派生类自己的指针，会指向自己的最前面
// 因此这道题，p1指向[Base1]，p3因为要指向最前面，因此也指向[Base1]
// 而p2要指向[Base2]，因此它就和p1与p3不同
// https://blog.csdn.net/2401_87290252/article/details/153112310
