#include<iostream>
#include<string>
#include<algorithm>
using namespace std;

//字符串相加 （高精度算法）
//https://leetcode.cn/problems/add-strings/submissions/
class Solution {
public:
	string addStrings(string num1, string num2) {
		int i = num1.size() - 1;
		int j = num2.size() - 1;
		int carry = 0;
		string result;
		result.reserve(max(num1.size(), num2.size()) + 1);
		while (i >= 0 || j >= 0 || carry > 0) {
			int digit1 = (i >= 0) ? num1[i--] - '0' : 0;
			int digit2 = (j >= 0) ? num2[j--] - '0' : 0;
			int sum = digit1 + digit2 + carry;
			carry = sum / 10;
			result.push_back('0' + sum % 10);
		}
		reverse(result.begin(), result.end());
		return result;
	}
};
