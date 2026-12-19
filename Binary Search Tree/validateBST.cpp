#include<vector>
using namespace std;

//Leetcode 98. Validate Binary Search Tree

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
};

bool inorder(TreeNode* root, TreeNode*& prev){
    if(!root) return true;
    bool left = inorder(root->left, prev);
    if(!left) return false; 

    if(prev != nullptr && root->val <= prev->val){
        return false;
    }
    prev = root;

    int right = inorder(root->right, prev);
    return right;
}

//inorder traversal of a BST is in ascending order
bool isValidBST(TreeNode* root) {
    TreeNode* prev = nullptr;
    return inorder(root, prev);
}
