#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
using namespace std;

//Ñî»ÔÈý½Ç
//https://leetcode.cn/problems/pascals-triangle/description/
class Solution {
public:
	vector<vector<int>> generate(int numRows) {
		vector<vector<int>> ret;
		for (int i = 0; i < numRows; ++i) {
			vector<int> now;
			for (int j = 0; j <= i; ++j) {
				if (j == 0 || j == i)
					now.push_back(1);
				else {
					now.push_back((ret[i - 1])[j - 1] + (ret[i - 1])[j]);
				}
			}
			ret.push_back(now);
		}
		return ret;
	}
};









