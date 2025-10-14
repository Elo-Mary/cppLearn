#include<iostream>
using namespace std;

namespace bit
{
	template<class T>
	class stack
	{
	public:
		stack(int n = 4)
			:_a = new T[n]
			, _top(0)
			, _capacity(n)
		{ }

		void push(const T& x)
		{
			//TODO: 扩容
			_a[_top] = x;
		}

		void pop();

		~stack()
		{
			delete[] _a;
			_a = nullptr;
			_top = 0;
			_capacity = 0;
		}
	private:
		T* _a;
		int _top;
		int _capacity;
	};


	template<class T>
	void stack<T>::pop()//声明与定义分离时，在类名后面要加上 <T>
	{
		--_top;
	}
}

int main()
{
	try
	{
		//类模板一定要通过显示实例化
		bit::stack<int> st1;
		bit::stack<double> st2;
		st1.push(1);
		st1.push(2);
	
		st2.push(1.1);
		st2.push(2.2);
	}
	catch (const exception& e)
	{
		cout << e.what() << endl;
	}
	return 0;
}


