#pragma once
#include<iostream>
#include<cstring>
#include<cassert>
#include<initializer_list>

namespace my
{
	template<class T>//模板  声明与定义不要分离到两个文件.h .cpp
	class vector
	{
	public:
		typedef T* iterator;
		typedef const T* const_iterator;

		iterator begin()
		{
			return _start;
		}
		const_iterator begin() const
		{
			return _start;
		}
		iterator end()
		{
			return _finish;
		}
		const_iterator end() const
		{
			return _finish;
		}

		//vector()
		//{
		//}
		vector() = default;//强制编译器生成默认构造

		vector(std::initializer_list<T> il)
		{
			reserve(il.size());
			for (auto& e : il)
				push_back(e);
		}

		vector(const vector<T>& v)
			:_start(nullptr)
			, _finish(nullptr)
			, _end_of_storage(nullptr)
		{
			reserve(v.capacity());
			for (auto& e : v)
				push_back(e);
		}

		void swap(vector<T>& v)
		{
			std::swap(_start, v._start);
			std::swap(_finish, v._finish);
			std::swap(_end_of_storage, v._end_of_storage);
		}

		vector<T>& operator=(vector<T> v)
		{
			swap(v);
			return *this;
		}

		//vector(iterator first, iterator last)//这种写法只能传vector的迭代器
		//{
		//	while (first != last)
		//	{
		//		push_back(*first);
		//		++first;
		//	}
		//}
		//函数模板
		//任意类型容器迭代器初始化
		template<class InputIterator>
		vector(InputIterator first, InputIterator last)
		{
			while (first != last)
			{
				push_back(*first);
				++first;
			}
		}

		vector(size_t n, T val = T()){
			resize(n, val);
		}
		vector(int n, T val = T()) {
			resize(n, val);
		}
		vector(long n, T val = T()) {
			resize(n, val);
		}

		~vector()
		{
			if (_start)
			{
				delete[] _start;
				_start = _finish = _end_of_storage = nullptr;
			}
		}

		void reserve(size_t n)
		{
			if (n > capacity())
			{
				size_t realSize = size();
				T* tmp = new T[n];
				if (_start)
				{
					//memcpy(tmp, _start, size() * sizeof(T)); //无法处理string等类所需的深拷贝
					for (size_t i = 0; i < realSize; ++i)
						tmp[i] = _start[i];
					delete[] _start;
				}
				_start = tmp;
				_finish = _start + realSize;
				_end_of_storage = _start + n;
			}
		}

		void resize(size_t n, T val = T())//模板给缺省值时，直接给一个匿名对象
		{
			if (n > size())
			{
				reserve(n);
				while (_finish != _start + n)
				{
					*_finish = val;
					++_finish;
				}
			}
			else
			{
				_finish = _start + n;
			}
		}

		T& operator[](size_t i)
		{
			assert(i < size());
			return _start[i];
		}
		const T& operator[](size_t i) const
		{
			assert(i < size());
			return _start[i];
		}

		void clear()
		{
			_finish = _start;
		}

		size_t size() const
		{
			return _finish - _start;
		}

		size_t capacity() const
		{
			return _end_of_storage - _start;
		}

		void push_back(const T& x)
		{
			if (_finish == _end_of_storage) {
				reserve(capacity() == 0 ? 4 : 2 * capacity());
			}
			*_finish = x;
			++_finish;
		}

		bool empty() const
		{
			return _start == _finish;
		}

		void pop_back()
		{
			assert(!empty());
			--_finish;
		}

		iterator insert(iterator pos, const T& x)
		{
			assert(pos >= _start && pos <= _finish);
			if (_finish == _end_of_storage) {
				size_t offset = pos - _start; //下面开辟新框架会导致“迭代器失效”，因此要提前计算好偏移量
				reserve(capacity() == 0 ? 4 : 2 * capacity());
				pos = _start + offset; //更新pos，防止迭代器失效
			}
			iterator end = _finish - 1;
			while (end >= pos)
			{
				*(end + 1) = *end;
				--end;
			}
			*pos = x;
			++_finish;
			return pos;
		}

		iterator erase(iterator pos)
		{
			assert(pos >= _start && pos < _finish);
			iterator it = pos;
			while (it != _finish)
			{
				*it = *(it + 1);
				++it;
			}
			--_finish;
			return pos;
		}



	private:
		iterator _start = nullptr;
		iterator _finish = nullptr;
		iterator _end_of_storage = nullptr;
	};
}

// 由deepseek生成的insert函数
//void insert(iterator pos, const T& x)
//{
//	assert(pos >= _start && pos <= _finish);
//	size_t offset = pos - _start; //求出偏移量
//	if (_finish == _end_of_storage) {
//		reserve(capacity() == 0 ? 4 : capacity() * 2);
//	}
//	pos = _start + offset;
//	// 使用uninitialized_copy或手动移动来保证异常安全
//	if (pos < _finish) {
//		// 在末尾构造一个临时对象，然后向后移动
//		new (_finish) T(*(_finish - 1));  // 使用placement new
//		++_finish;
//		// 从后往前移动元素
//		std::copy_backward(pos, _finish - 2, _finish - 1);
//		// 在插入位置赋值新值
//		*pos = x;
//	}
//	else {
//		// 插入在末尾的情况
//		new (_finish) T(x);  // 直接构造
//		++_finish;
//	}
//}
