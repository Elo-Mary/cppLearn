#define _CRT_SECURE_NO_WARNINGS 1
#include<iostream>
#include<functional>
#include<memory>
using std::cout;
using std::endl;

namespace my1
{
	template<class T>
	class shared_ptr
	{
	public:
		shared_ptr(T* ptr = nullptr)
			:_ptr(ptr)
			, _pcount(new int(1))
		{
		}

		template<class D>
		shared_ptr(T* ptr, D del)
			: _ptr(ptr)
			, _pcount(new int(1))
			, _del(del)
		{
		}

		shared_ptr(const shared_ptr<T>& sp)
			:_ptr(sp._ptr)
			, _pcount(sp._pcount)
			, _del(sp._del)
		{
			++(*_pcount);
		}

		void release()
		{
			if (--(*_pcount) == 0)  //最后一个管理资源的对象进行释放
			{
				//delete _ptr;
				_del(_ptr);
				delete _pcount;
			}
		}

		shared_ptr<T>& operator=(const shared_ptr<T>& sp)
		{
			if (_ptr != sp._ptr)
			{
				release();
				_ptr = sp._ptr;
				_pcount = sp._pcount;
				++(*_pcount);
				_del = sp._del;
			}
			return *this;
		}

		~shared_ptr()
		{
			release();
		}

		T* get() const
		{
			return _ptr;
		}
		int use_count() const
		{
			return *_pcount;
		}

		T& operator*()
		{
			return *_ptr;
		}
		T* operator->()
		{
			return _ptr;
		}
		T& operator[](int i)
		{
			return _ptr[i];
		}

	private:
		T* _ptr;
		int* _pcount;
		std::function<void(T*)> _del = [](T* ptr) {delete ptr; };
	};

	// weak_ptr不增加引用次数
	template<class T>
	class weak_ptr
	{
	public:
		weak_ptr()
		{
		}
		weak_ptr(const weak_ptr<T>& sp)
			:_ptr(sp.get())
		{
		}
		weak_ptr<T>& operator=(const weak_ptr<T>& sp)
		{
			_ptr = sp._ptr;
			return *this;
		}

	private:
		T* _ptr = nullptr;
	};
	/*
	* 真正的weak_ptr远比这个要复杂，虽然它不增加shared_ptr的次数
	* 但是它自己本身也有计数
	* https://legacy.cplusplus.com/reference/memory/weak_ptr/
	*/
}

struct ListNode
{
	int _data;
	//std::shared_ptr<ListNode> _next;
	//std::shared_ptr<ListNode> _prev;
	std::weak_ptr<ListNode> _next;
	std::weak_ptr<ListNode> _prev;

	ListNode(int val)
		:_data(val)
		, _next()
		, _prev()
	{
	}

	~ListNode()
	{
		cout << "~ListNode()" << endl;
	}
};

void test41()
{
	std::shared_ptr<ListNode> n1(new ListNode(1));
	std::shared_ptr<ListNode> n2(new ListNode(2));

	cout << n1.use_count() << endl;
	cout << n2.use_count() << endl;

	n1->_next = n2;
	n2->_prev = n1;

	cout << n1.use_count() << endl;
	cout << n2.use_count() << endl;
}

void test42()
{
	std::shared_ptr<std::string>sp1(new std::string("111111"));
	std::shared_ptr<std::string> sp2(sp1);
	std::weak_ptr<std::string> wp = sp1;

	cout << wp.expired() << endl;
	cout << wp.use_count() << endl;

	// sp1和sp2都指向了其他资源，则weak_ptr就过期了
	sp1 = std::make_shared<std::string>("222222");
	cout << wp.expired() << endl;
	cout << wp.use_count() << endl;

	sp2 = std::make_shared<std::string>("333333");
	cout << wp.expired() << endl;
	cout << wp.use_count() << endl;  //变成0，此时已经过期

	// 如何防止过期
	wp = sp1;
	//std::shared_ptr<string> sp3 = wp.lock();
	auto sp3 = wp.lock();
	cout << wp.expired() << endl;
	cout << wp.use_count() << endl;
	sp1.reset();

	*sp3 += "###";	cout << *sp1 << endl;
	/*
	* 要访问资源时，lock出一个全新的shared_ptr对象
	* https://www.kimi.com/chat/19ab8c02-11d2-819d-8000-09a3684097b9
	* https://blog.csdn.net/2401_87290252/article/details/155226700
	*/
}

int main()
{
	test42();
	return 0;
}