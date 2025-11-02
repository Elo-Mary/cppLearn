#pragma once
#include <vector>
#include <algorithm>

template<class K>
struct HashFunc
{
	size_t operator()(const K& key)
	{
		return (size_t)key;
	}
};

template<>
struct HashFunc<std::string>
{
	// change to BKDR
	size_t operator()(const std::string& str)
	{
		size_t hash = 0;
		for (auto& ch : str)
			hash += ch;
		return hash;
	}
};

inline unsigned long __stl_next_prime(unsigned long n)
{
	// Note: assumes long is at least 32 bits.
	static const int __stl_num_primes = 28;
	static const unsigned long __stl_prime_list[__stl_num_primes] =
	{
		53, 97, 193, 389, 769,
		1543, 3079, 6151, 12289, 24593,
		49157, 98317, 196613, 393241, 786433,
		1572869, 3145739, 6291469, 12582917, 25165843,
		50331653, 100663319, 201326611, 402653189, 805306457,
		1610612741, 3221225473, 4294967291
	};
	const unsigned long* first = __stl_prime_list;
	const unsigned long* last = __stl_prime_list + __stl_num_primes;
	const unsigned long* pos = std::lower_bound(first, last, n);
	return pos == last ? *(last - 1) : *pos;
}

namespace open_address
{
	enum Status
	{
		EXIST,
		EMPTY,
		DELETE
	};

	template<class K, class V>
	struct HashData
	{
		std::pair<K, V> _kv;
		Status _status = EMPTY;
	};

	template<class K, class V, class Hash = HashFunc<K>>
	class HashTable
	{
		//typedef HashData<K, V> HashData;

	public:
		HashTable()
			:_tables(__stl_next_prime(1))
			, _n(0)
		{
		}

		bool Insert(const std::pair<K, V>& kv)
		{
			if (Find(kv.first))
				return false;
			if ((double)_n / (double)_tables.size() >= 0.7)
			{
				//std::vector<HashTable> newtables(2 * _tables.size());
				//for (auto& data : _tables)
				//{
				//	if (data._status == EXIST)
				//	{
				//		// TODO: 将就数据依次插入新表
				//	}
				//}
				//_tables.swap(newtables);

				HashTable<K, V, Hash> newHT;
				newHT._tables.resize(__stl_next_prime(_tables.size() + 1));
				for (auto& data : _tables)
				{
					if (data._status == EXIST)
						newHT.Insert(data._kv);
				}
				_tables.swap(newHT._tables);
			}
			Hash hs;
			size_t hash0 = hs(kv.first) % _tables.size();
			size_t hashi = hash0;
			size_t i = 1;
			while (_tables[hashi]._status == EXIST)
			{
				hashi = (hash0 + i) % _tables.size();
				++i;
			}
			_tables[hashi]._kv = kv;
			_tables[hashi]._status = EXIST;
			++_n;
			return true;
		}

		HashData<K, V>* Find(const K& key)
		{
			Hash hs;
			size_t hash0 = hs(key) % _tables.size();
			size_t hashi = hash0;
			size_t i = 1;
			while (_tables[hashi]._status != EMPTY)
			{
				if (_tables[hashi]._status == EXIST && _tables[hashi]._kv.first == key)
					return &_tables[hashi];
				hashi = (hash0 + i) % _tables.size();
				++i;
			}
			return nullptr;
		}

		bool Erase(const K& key)
		{
			auto* ptr = Find(key);
			if (ptr)
			{
				ptr->_status = DELETE;
				--_n;
				return true;
			}
			else
				return false;
		}

	private:
		std::vector<HashData<K, V>> _tables;
		size_t _n = 0;
	};

	void TestHT1()
	{
		HashTable<int, int> ht;
		int a[] = { 19,30,5,36,13,20,21,12,58 };
		for (auto& e : a)
			ht.Insert({ e,e });
		//for (size_t i = 100; i < 200; ++i)
		//{
		//	ht.Insert({ i,i });
		//}
		//ht.Insert({ 15,15 });
		std::cout << ht.Find(5) << std::endl;
		ht.Erase(5);
		std::cout << ht.Find(5) << std::endl;
		std::cout << ht.Find(58) << std::endl;
	}

	struct StringHashFunc
	{
		// change to BKDR
		size_t operator()(const std::string& str)
		{
			size_t hash = 0;
			for (auto& ch : str)
				hash += ch;
			return hash;
		}
	};

	void TestHT2()
	{
		HashTable<std::string, std::string, StringHashFunc> dict;
		dict.Insert({ "insert","插入" });

		auto ptr = dict.Find("insert");
		if (ptr)
			std::cout << ptr->_kv.second << std::endl;

		//字符串哈希 - BKDR
		//https://blog.csdn.net/wanglx_/article/details/40400693
	}
}


namespace hash_bucket
{
	template<class K, class V>
	struct HashNode
	{
		std::pair<K, V> _kv;
		HashNode<K, V>* _next;

		HashNode(const std::pair<K, V> kv)
			:_kv(kv)
			, _next(nullptr)
		{
		}
	};

	template<class K, class V, class Hash = HashFunc<K>>
	class HashTable
	{
		typedef HashNode<K, V> Node;
	public:
		HashTable()
			:_tables(__stl_next_prime(1), nullptr)
			, _n(0)
		{
		}

		~HashTable()
		{
			for (size_t i = 0; i < _tables.size(); ++i)
			{
				Node* cur = _tables[i];
				while (cur)
				{
					Node* next = cur->_next;
					delete cur;
					cur = next;
				}
				_tables[i] = nullptr;
			}
		}

		bool Insert(const std::pair<K, V>& kv)
		{
			if (Find(kv.first))
				return false;
			Hash hs;
			if (_n == _tables.size())
			{
				std::vector<Node*> newtables(__stl_next_prime(_tables.size() + 1));
				for (size_t i = 0; i < _tables.size(); ++i)
				{
					Node* cur = _tables[i];
					while (cur)
					{
						Node* next = cur->_next;
						size_t hashi = hs(cur->_kv.first) % newtables.size();
						cur->_next = newtables[hashi];
						newtables[hashi] = cur;
						cur = next;
					}
					_tables[i] = nullptr;
				}
				_tables.swap(newtables);
			}
			size_t hashi = hs(kv.first) % _tables.size();
			Node* newNode = new Node(kv);
			newNode->_next = _tables[hashi];
			_tables[hashi] = newNode;
			++_n;
			return true;
		}

		Node* Find(const K& key)
		{
			Hash hs;
			size_t hashi = hs(key) % _tables.size();
			Node* cur = _tables[hashi];
			while (cur)
			{
				if (cur->_kv.first == key)
					return cur;
				cur = cur->_next;
			}
			return nullptr;
		}

		bool Erase(const K& key)
		{
			Hash hs;
			size_t hashi = hs(key) % _tables.size();
			Node* prev = nullptr;
			Node* cur = _tables[hashi];
			while (cur)
			{
				if (cur->_kv.first == key)
				{
					if (prev == nullptr)
						_tables[hashi] = cur->_next;
					else
						prev->_next = cur->_next;
					delete cur;
					return true;
				}
				prev = cur;
				cur = cur->_next;
			}
			return false;
		}

	private:
		//std::vector<std::list<std::pair<K, V>>> _tables;
		std::vector<Node*> _tables;
		size_t _n = 0;
	};

	void TestHT1()
	{
		HashTable<int, int> ht;
		int a[] = { 19,30,5,36,13,20,21,12,24,96 };
		for (auto& e : a)
			ht.Insert({ e,e });
		for (size_t i = 100; i < 200; ++i)
		{
			ht.Insert({ i,i });
		}
		ht.Erase(30);
		ht.Erase(19);
		ht.Erase(96);
	}

	void TestHT2()
	{
		HashTable<std::string, std::string> dict;
		dict.Insert({ "insert","插入" });

		auto ptr = dict.Find("insert");
		if (ptr)
			std::cout << ptr->_kv.second << std::endl;

		//字符串哈希 - BKDR
		//https://blog.csdn.net/wanglx_/article/details/40400693
	}
}