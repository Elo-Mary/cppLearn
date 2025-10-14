#include<iostream>
#include<algorithm>
#include<string>
#include<stack>
#include<queue>
using namespace std;

//最小栈
//https://leetcode.cn/problems/min-stack/
class MinStack {
public:
	void push(int val) {
		st.push(val);
		if (minSt.empty() || val <= minSt.top())
			minSt.push(val);
	}

	void pop() {
		if (st.top() == minSt.top())
			minSt.pop();
		st.pop();
	}

	int top() { return st.top(); }

	int getMin() { return minSt.top(); }

private:
	stack<int> st;
	stack<int> minSt;
};
/**
 * Your MinStack object will be instantiated and called as such:
 * MinStack* obj = new MinStack();
 * obj->push(val);
 * obj->pop();
 * int param_3 = obj->top();
 * int param_4 = obj->getMin();
 */

 //逆波兰表达式
 //https://leetcode.cn/problems/evaluate-reverse-polish-notation/
class Solution {
public:
	int evalRPN(vector<string>& tokens) {
		stack<int> st;
		for (auto& e : tokens) {
			if (e[e.size() - 1] >= '0' && (e[e.size() - 1]) <= '9')
				st.push(stoi(e));
			else {
				int a2 = st.top();
				st.pop();
				int a1 = st.top();
				st.pop();
				if (e[0] == '+')
					st.push(a1 + a2);
				else if (e[0] == '-')
					st.push(a1 - a2);
				else if (e[0] == '*')
					st.push(a1 * a2);
				else if (e[0] == '/')
					st.push(a1 / a2);
			}
		}
		return st.top();
	}
};

//二叉树的层序遍历
//https://leetcode.cn/problems/binary-tree-level-order-traversal/
struct TreeNode {
	int val;
	TreeNode* left;
	TreeNode* right;
	TreeNode() : val(0), left(nullptr), right(nullptr) {}
	TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
	TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left),
		right(right) {
	}
};
class Solution1 {
public:
	vector<vector<int>> levelOrder(TreeNode* root) {
		queue<TreeNode*> q;
		int i = 1;
		vector<vector<int>> ret;
		if (root != nullptr)
			q.push(root);
		while (!q.empty()) {
			int size = q.size();
			vector<int> now;
			while (size--) {
				TreeNode* cur = q.front();
				now.push_back(cur->val);
				if (cur->left != nullptr) {
					q.push(cur->left);
				}
				if (cur->right != nullptr) {
					q.push(cur->right);
				}
				q.pop();
			}
			ret.push_back(now);
		}
		return ret;
	}
};