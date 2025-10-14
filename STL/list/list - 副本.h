#pragma once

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

	template<class T>
	struct __list_iterator
	{
		typedef list_node<T> Node;
		Node* _node;

		__list_iterator(Node* node)
			:_node(node)
		{
		}

		// 不需要写析构函数、拷贝构造函数
		// 虽然成员有指针，但是指向的资源不属于该类
		// 这个情况需要使用浅拷贝

		T& operator*()
		{
			return _node->_data;
		}
		// 不能使用 const T& operator*() const 来实现const_iterator
		// 因为调用它需要const iterator，而实际使用场景几乎不可能出现

		__list_iterator<T>& operator++()
		{
			_node = _node->_next;
			return *this;
		}
		__list_iterator<T>& operator++(int)
		{
			__list_iterator<T> ret(*this);
			_node = _node->_next;
			return ret;
		}

		__list_iterator<T>& operator--()
		{
			_node = _node->_prev;
			return *this;
		}
		__list_iterator<T>& operator--(int)
		{
			__list_iterator<T> ret(*this);
			_node = _node->_prev;
			return ret;
		}

		bool operator!=(const __list_iterator& it) const
		{
			return _node != it._node;
		}
		bool operator==(const __list_iterator& it) const
		{
			return _node == it._node;
		}
	};

	template<class T>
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
	};

	template<class T>
	class list
	{
		typedef list_node<T> Node;
	public:
		typedef __list_iterator<T> iterator;
		typedef __list_const_iterator<T> const_iterator;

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

		list()
		{
			_head = new Node;
			_head->_next = _head;
			_head->_prev = _head;
		}

		~list()
		{
			iterator it = begin();
			while (it != end())
			{
				it = erase(it);
			}
			delete _head;
			_head = nullptr;
		}

		iterator erase(iterator it)
		{
			return it;
		}

		void push_back(const T& x)
		{
			Node* newNode = new Node(x);
			newNode->_prev = _head->_prev;
			newNode->_next = _head;
			_head->_prev->_next = newNode;
			_head->_prev = newNode;
		}

	private:
		Node* _head;
	};
}
