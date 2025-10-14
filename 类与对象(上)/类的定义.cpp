//这节课主要涉及访问限定符,封装等知识,与Java类似,略写

#include<iostream>
#include <cassert>

//using namespace std;
//class Stack
//{
//public:
//	// 成员函数
//	void Init(int n = 4)
//	{
//		array = (int*)malloc(sizeof(int) * n);
//		if (nullptr == array)
//		{
//			perror("malloc申请空间失败");
//			return;
//		}
//		capacity = n;
//		top = 0;
//	}
//	void Push(int x)
//	{
//		// ...扩容
//		array[top++] = x;
//	}
//	int Top()
//	{
//		assert(top > 0);
//		return array[top - 1];
//	}
//	void Destroy()
//	{
//		free(array);
//		array = nullptr;
//		top = capacity = 0;
//	}
//private:
//	// 成员变量
//	int* array;
//	size_t capacity;
//	size_t top;
//}; // 分号不能省略
//int main()
//{
//	Stack st;
//	st.Init();
//	st.Push(1);
//	st.Push(2);
//	cout << st.Top() << endl;
//	st.Destroy();
//	return 0;
//}


//class Date
//{
//public:
//	void Init(int year, int month, int day)
//	{
//		_year = year;
//		_month = month;
//		_day = day;
//	}
//private:
//	// 为了区分成员变量，一般习惯上成员变量(非硬性要求)
//	// 会加一个特殊标识，如_ 或者 m开头(member)
//	int _year; // year_ m_year
//	int _month;
//	int _day;
//};



//注意点:
//定义在类面的成员函数默认为inline
//不想内联就要声明与定义分离
//#include "F.h"
//int main()
//{
//	Stack s;
//	s.Init();
//	s.Push(3);
//	return 0;
//}