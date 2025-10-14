#pragma once
#include <initializer_list>

namespace my
{
	template<class T>
	struct list_node
	{
		T			  _data;
		list_node<T>* _next;
		list_node<T>* _prev;

		list_node(const T& x = T())
			:_data(x)
			, _next(nullptr)
			, _prev(nullptr)
		{
		}
	};

	template<class T, class Ref, class Ptr>
	struct __list_iterator
	{
		typedef list_node<T> Node;
		typedef __list_iterator<T, Ref, Ptr> Self;
		Node* _node;

		__list_iterator(Node* node)
			:_node(node)
		{
		}

		// 不需要写析构函数、拷贝构造函数
		// 虽然成员有指针，但是指向的资源不属于该类
		// 这个情况需要使用浅拷贝

		Ref operator*()
		{
			return _node->_data;
		}
		// 不能使用 const T& operator*() const 来实现const_iterator
		// 因为调用它需要const iterator，而实际使用场景几乎不可能出现

		Ptr operator->()
		{
			return &_node->_data;
		}

		Self& operator++()
		{
			_node = _node->_next;
			return *this;
		}
		Self& operator++(int)
		{
			Self ret(*this);
			_node = _node->_next;
			return ret;
		}

		Self& operator--()
		{
			_node = _node->_prev;
			return *this;
		}
		Self& operator--(int)
		{
			Self ret(*this);
			_node = _node->_prev;
			return ret;
		}

		bool operator!=(const Self& it) const
		{
			return _node != it._node;
		}
		bool operator==(const Self& it) const
		{
			return _node == it._node;
		}
	};

	/*template<class T>
	struct __list_const_iterator
	{
		typedef list_node<T> Node;
		Node* _node;

		__list_const_iterator(Node* node)
			:_node(node)
		{
		}

		const T& operator*()
		{
			return _node->_data;
		}

		__list_const_iterator<T>& operator++()
		{
			_node = _node->_next;
			return *this;
		}
		__list_const_iterator<T>& operator++(int)
		{
			__list_const_iterator<T> ret(*this);
			_node = _node->_next;
			return ret;
		}

		__list_const_iterator<T>& operator--()
		{
			_node = _node->_prev;
			return *this;
		}
		__list_const_iterator<T>& operator--(int)
		{
			__list_const_iterator<T> ret(*this);
			_node = _node->_prev;
			return ret;
		}

		bool operator!=(const __list_const_iterator& it) const
		{
			return _node != it._node;
		}
		bool operator==(const __list_const_iterator& it) const
		{
			return _node == it._node;
		}
	};*/

	template<class T>
	class list
	{
		typedef list_node<T> Node;
	public:
		typedef __list_iterator<T, T&, T*> iterator;
		typedef __list_iterator<T, const T&, const T*> const_iterator;
		//typedef __list_const_iterator<T> const_iterator;

		iterator begin()
		{
			return iterator(_head->_next);
		}
		iterator end()
		{
			return iterator(_head);
		}
		const_iterator begin() const
		{
			return const_iterator(_head->_next);
		}
		const_iterator end() const
		{
			return const_iterator(_head);
		}

		void empty_init()
		{
			_head = new Node;
			_head->_next = _head;
			_head->_prev = _head;
		}
		list()
		{
			empty_init();
		}
		list(const list<T>& lt)
		{
			empty_init();
			for (const auto& e : lt)
			{
				push_back(e);
			}
		}
		list(initializer_list<T> il)
		{
			empty_init();
			for (const auto& e : il)
			{
				push_back(e);
			}
		}

		void swap(list<T>& lt)
		{
			std::swap(_head, lt._head);
			std::swap(_size, lt._size);
		}
		list<T>& operator=(list<T> lt)
		{
			swap(lt);
			return *this;
		}
		//list<T>& operator=(const list<T>& lt)
		//{
		//	if (this != &lt)
		//	{
		//		clear();
		//		for (const auto& e : lt)
		//		{
		//			push_back(e);
		//		}
		//	}
		//	return *this;
		//}

		~list()
		{
			clear();
			delete _head;
			_head = nullptr;
		}

		void clear()
		{
			iterator it = begin();
			while (it != end())
			{
				it = erase(it);
			}
			_size = 0;
		}

		void push_back(const T& x)
		{
			insert(end(), x);
		}
		void push_front(const T& x)
		{
			insert(begin(), x);
		}

		void pop_back()
		{
			erase(--end());
		}
		void pop_front()
		{
			erase(begin());
		}

		iterator insert(iterator pos, const T& val)
		{
			Node* cur = pos._node;
			Node* newNode = new Node(val);
			newNode->_next = cur;
			newNode->_prev = cur->_prev;
			cur->_prev->_next = newNode;
			cur->_prev = newNode;
			++_size;
			return iterator(newNode);
		}

		iterator erase(iterator pos)
		{
			Node* cur = pos._node;
			iterator ret = cur->_next;
			cur->_prev->_next = cur->_next;
			cur->_next->_prev = cur->_prev;
			delete cur;
			cur = nullptr;
			--_size;
			return ret;
		}

		size_t size() const
		{
			return _size;
		}

	private:
		Node* _head;
		size_t _size = 0;
	};
}
