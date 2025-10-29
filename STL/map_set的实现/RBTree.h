#pragma once
#include <iostream>

enum Color
{
	RED,
	BLACK
};

template<class T>
struct RBTreeNode
{
	T _data;
	RBTreeNode<T>* _left;
	RBTreeNode<T>* _right;
	RBTreeNode<T>* _parent;
	Color _col;
	RBTreeNode(const T& data)
		:_data(data)
		, _left(nullptr)
		, _right(nullptr)
		, _parent(nullptr)
	{
	}
};

template<class T, class Ref, class Ptr>
struct TreeIterator
{
	typedef RBTreeNode<T> Node;
	typedef TreeIterator<T, Ref, Ptr> Self;
	Node* _node;

	TreeIterator(Node* node)
		:_node(node)
	{
	}

	Ref operator*()
	{
		return _node->_data;
	}

	Ptr operator->()
	{
		return &_node->_data;
	}

	bool operator!=(const Self& s) const
	{
		return _node != s._node;
	}

	bool operator==(const Self& s) const
	{
		return _node == s._node;
	}

	Self& operator++()
	{
		if (_node->_right)
		{
			Node* cur = _node->_right;
			while (cur->_left)
				cur = cur->_left;
			_node = cur;
		}
		else
		{
			Node* cur = _node;
			Node* parent = cur->_parent;
			while (parent && cur == parent->_right)
			{
				cur = parent;
				parent = parent->_parent;
			}
			_node = parent;
		}
		return *this;
	}
};

template<class K, class T, class KeyOfT>
class RBTree
{
	typedef RBTreeNode<T> Node;

public:
	typedef TreeIterator<T, T&, T*> Iterator;
	typedef TreeIterator<T, const T&, const T*> ConstIterator;

	Iterator Begin()
	{
		Node* min = _root;
		while (min && min->_left)
			min = min->_left;
		return Iterator(min);
	}

	Iterator End()
	{
		return Iterator(nullptr);
	}

	std::pair<Iterator, bool> Insert(const T& data)
	{
		if (_root == nullptr)
		{
			_root = new Node(data);
			_root->_col = BLACK;
			return { Iterator(_root),true };
		}
		Node* cur = _root;
		Node* parent = nullptr;
		while (cur)
		{
			if (KeyOfT()(data) < KeyOfT()(cur->_data))
			{
				parent = cur;
				cur = cur->_left;
			}
			else if (KeyOfT()(data) > KeyOfT()(cur->_data))
			{
				parent = cur;
				cur = cur->_right;
			}
			else
				return { Iterator(cur),false };
		}
		cur = new Node(data);
		Node* newNode = cur;
		cur->_col = RED;
		if (KeyOfT()(parent->_data) < KeyOfT()(data))
			parent->_right = cur;
		else
			parent->_left = cur;
		cur->_parent = parent;
		while (parent && parent->_col == RED)
		{
			Node* grandfather = parent->_parent;
			if (grandfather->_left == parent)
			{
				Node* uncle = grandfather->_right;
				if (uncle && uncle->_col == RED)// uncle is RED
				{
					parent->_col = BLACK;
					uncle->_col = BLACK;
					grandfather->_col = RED;
					cur = grandfather;
					parent = cur->_parent;
				}
				else// Not uncle or uncle is BLACK
				{
					if (cur == parent->_left)// cur is parent->left => µ¥Ðý
					{
						RotateR(grandfather);
						parent->_col = BLACK;
						grandfather->_col = RED;
					}
					else// cur is parent->right => Ë«Ðý
					{
						RotateL(parent);
						RotateR(grandfather);
						grandfather->_col = RED;
						cur->_col = BLACK;
					}
					break;
				}
			}
			else// parent is grand->right
			{
				Node* uncle = grandfather->_left;
				if (uncle && uncle->_col == RED)// uncle is RED
				{
					parent->_col = BLACK;
					uncle->_col = BLACK;
					grandfather->_col = RED;
					cur = grandfather;
					parent = cur->_parent;
				}
				else// Not uncle or uncle is BLACK
				{
					if (cur == parent->_right)// cur is parent->right => µ¥Ðý
					{
						RotateL(grandfather);
						parent->_col = BLACK;
						grandfather->_col = RED;
					}
					else// cur is parent->left => Ë«Ðý
					{
						RotateR(parent);
						RotateL(grandfather);
						grandfather->_col = RED;
						cur->_col = BLACK;
					}
					break;
				}
			}
		}
		_root->_col = BLACK;
		return { Iterator(newNode),true };
	}

	void InOrder()
	{
		_InOrder(_root);
		std::cout << std::endl;
	}

	Node* Find(const K& key)
	{
		Node* cur = _root;
		while (cur)
		{
			if (KeyOfT()(cur->_data) < key)
			{
				cur = cur->_right;
			}
			else if (KeyOfT()(cur->_data) > key)
			{
				cur = cur->_left;
			}
			else
			{
				return cur;
			}
		}
		return nullptr;
	}

private:
	void RotateR(Node* parent)
	{
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		Node* grandParent = parent->_parent;
		parent->_left = subLR;
		if (subLR)
			subLR->_parent = parent;
		if (parent == _root)
		{
			_root = subL;
			subL->_parent = nullptr;
		}
		else
		{
			if (grandParent->_left == parent)
				grandParent->_left = subL;
			else
				grandParent->_right = subL;
			subL->_parent = grandParent;
		}
		subL->_right = parent;
		parent->_parent = subL;
	}

	void RotateL(Node* parent)
	{
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		Node* grandParent = parent->_parent;
		parent->_right = subRL;
		if (subRL)
			subRL->_parent = parent;
		if (parent == _root)
		{
			_root = subR;
			subR->_parent = nullptr;
		}
		else
		{
			if (grandParent->_left == parent)
				grandParent->_left = subR;
			else
				grandParent->_right = subR;
			subR->_parent = grandParent;
		}
		parent->_parent = subR;
		subR->_left = parent;
	}

	void _InOrder(Node* root)
	{
		if (root == nullptr)
			return;
		_InOrder(root->_left);
		std::cout << root->_kv.first << ":" << root->_kv.second << std::endl;
		_InOrder(root->_right);
	}

private:
	Node* _root = nullptr;
};