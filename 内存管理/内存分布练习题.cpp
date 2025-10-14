#include<iostream>
using namespace std;
int globalVar = 1;
static int staticGlobalVar = 1;
void Test()
{
	static int staticVar = 1;
	int localVar = 1;
	int num1[10] = { 1, 2, 3, 4 };
	char char2[] = "abcd";
	const char* pChar3 = "abcd";
	int* ptr1 = (int*)malloc(sizeof(int) * 4);
	int* ptr2 = (int*)calloc(4, sizeof(int));
	int* ptr3 = (int*)realloc(ptr2, sizeof(int) * 4);
	free(ptr1);
	free(ptr3);
}
//1. 选择题：
//选项 : A.栈 B.堆 C.数据段(静态区) D.代码段(常量区)
//globalVar在哪里？____									//C
//staticGlobalVar在哪里？____							//C
//staticVar在哪里？____									//C
//localVar在哪里？____									//A
//num1 在哪里？____										//A
// 
//char2在哪里？____										//A
//* char2在哪里？___									//A
//pChar3在哪里？____									//A
//* pChar3在哪里？____									//D
//ptr1在哪里？____										//A
//* ptr1在哪里？____									//B


//加餐
void Test2()
{
	const int x = 10;									//栈, C语言说过这个是常变量,const意为不能直接修改, 因此只属于栈,不属于常量
	int y = 1;
}

