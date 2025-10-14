#include<iostream>
#include<algorithm>
#include<string>
#include<vector>

// 代码复用：
// 继承is-a 和 组合has-a
// 组合参考stack和queue复用了deque/vector的代码，
// 这种嵌套使用其它类就叫组合

// 类的继承
class Person
{
public:
	void identity()
	{
		std::cout << _name << std::endl;
	}
protected:
	std::string _name = "null";
	std::string _address;
	std::string _tel;
	int _age = 1;
};

class Student : public Person
{
public:
	void studying()
	{
	}
protected:
	int _stunum; // 学号
};

class Teacher : public Person
{
public:
	void teaching()
	{
	}

protected:
	std::string title;
};

//int main()
//{
//	Student s;
//	Teacher t;
//	s.identity();
//	t.identity();
//
//	return 0;
//}



//template<class T>
//class vector
//{};
// stack和vector的关系，既符合is-a，也符合has-a


//类模板的继承
namespace my
{
	template<class T>
	class stack : public std::vector<T>
	{
	public:
		void push(const T& x)
		{
			// 基类是类模板时，需要指定一下类域，
			// 否则编译报错:error C3861: “push_back”: 找不到标识符
			// 因为stack<int>实例化时，也实例化vector<int>了
			// 但是模版是按需实例化，push_back等成员函数未实例化，所以找不到
			// 指定类域之后，成员函数也会进行实例化
			std::vector<T>::push_back(x);
			//push_back(x);
		}
		void pop()
		{
			std::vector<T>::pop_back();
		}
		const T& top()
		{
			return std::vector<T>::back();
		}
		bool empty()
		{
			return std::vector<T>::empty();
		}
	};
}

//int main()
//{
//	my::stack<int> st;
//	st.push(1);
//	st.push(2);
//	st.push(3);
//	while (!st.empty())
//	{
//		std::cout << st.top() << " ";
//		st.pop();
//	}
//	return 0;
//}
