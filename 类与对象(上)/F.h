#pragma once
#include <iostream>
#include <cassert>
using namespace std;
class Stack
{
public:
	void Init(int n = 4);
	void Push(int x)//直接在.h中定义的就是inline
	{
		// ...扩容
		array[top++] = x;
	}
	int Top();
	void Destroy();
private:
	int* array;
	size_t capacity;
	size_t top;
};