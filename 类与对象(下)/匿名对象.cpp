//用 类型(实参) 定义出来的对象叫做匿名对象，相比之前我们定义的 类型 对象名(实参) 定义出来的叫有名对象
//匿名对象生命周期只在当前一行，一般临时定义一个对象当前用一下即可，就可以定义匿名对象

#include<iostream>
#include<algorithm>
#include<functional>
using namespace std;

class N
{
public:
	N(int x = 1)
	{ }

	int f1()
	{
		return 812;
	}
};

int main()
{
	//有名对象
	N n1;
	N n2(1);

	//匿名对象
	N();
	N(1);
	//一般出现在传参时编译器自动产生
	//生命周期只在当前一行, 即用即销毁

	//可用来一次性调用函数
	cout << N().f1() << endl;

	int val[] = { 40,10,100,90,20,15 };
	/*greater<int> use;
	sort(val, val + 6, use);*/
	sort(val, val + 6, greater<int>());

	return 0;
}

