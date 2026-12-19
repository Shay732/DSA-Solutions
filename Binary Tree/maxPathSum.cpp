#include<algorithm>
#include<climits>
using namespace std;

//Leetcode 124. Binary Tree Maximum Path Sum

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(N), O(h)
int maxPathHeight(TreeNode* root, int& maxSum){
    if(!root) return 0;

    int maxLeftSum = max(0, maxPathHeight(root->left, maxSum)); //for negative numbers only, the answer path will have just one node, the largest negative number. We still can ignore negative path sums in those! 
    int maxRightSum = max(0, maxPathHeight(root->right, maxSum));

    maxSum = max(maxSum, (maxLeftSum) + (maxRightSum) + root->val);

    return max(maxLeftSum, maxRightSum) + root->val;    //return the max straight path sum from root 
}
int maxPathSum(TreeNode* root) {
    int maxSum = INT_MIN;
    int MPH = maxPathHeight(root, maxSum);
    return maxSum;
}