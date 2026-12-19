#include<climits>
#include<vector>
using namespace std;

//Leetcode 1008. Construct Binary Search Tree form Preorder Traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(n), O(h)
TreeNode* build(vector<int>& preorder, int& i, int bound) {
    if(i == preorder.size() || preorder[i] > bound){
        return nullptr;
    }

    TreeNode* root = new TreeNode(preorder[i]);
    i++;

    TreeNode* left = build(preorder, i, root->val); //root->val is the upper bound for left subtree
    root->left = left;

    TreeNode* right = build(preorder, i, bound); //bound of parent is the bound of the right subtree
    root->right = right;

    return root;
}

TreeNode* bstFromPreorder(vector<int>& preorder){
    int i = 0;
    return build(preorder, i, INT_MAX);
}