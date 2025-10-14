#include <iostream>
#include "F.h"

void Stack::Init(int n)
{
	array = (int*)malloc(sizeof(int) * n);
	if (nullptr == array)
	{
		perror("mallocÉêÇë¿Õ¼äÊ§°Ü");
		return;
	}
	capacity = n;
	top = 0;
}

int Stack::Top()
{
	assert(top > 0);
	return array[top - 1];
}

void Stack::Destroy()
{
	free(array);
	array = nullptr;
	top = capacity = 0;
}