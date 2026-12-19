#include<vector>
using namespace std;

//Leetcode 863. All Nodes Distance K in Binary Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
    
}