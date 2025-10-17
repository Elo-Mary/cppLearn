#include"BinarySearchTree.h"

void test1()
{
	int a[] = { 8, 3, 1, 10, 6, 4, 7, 14, 13 };
	BSTree<int> t1;
	for (auto e : a)
		t1.Insert(e);
	t1.InOrder();

	t1.Erase(8);
	t1.InOrder();

	t1.Erase(3);
	t1.InOrder();

	t1.Erase(14);
	t1.InOrder();

	t1.Erase(8);
	t1.InOrder();

	t1.Erase(6);
	t1.InOrder();

	for (auto e : a)
	{
		t1.Erase(e);
		t1.InOrder();
	}
}

int main()
{
	test1();
	return 0;
}