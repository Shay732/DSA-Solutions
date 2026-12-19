#include<iostream>
using namespace std;

//Leetcode 700. Search in a Binary Search Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(log n) avg case, O(1); O(n) worst case time
TreeNode* searchBST(TreeNode* root, int val) {
    TreeNode* curr = root;
    while(curr){
        if(val == curr->val) return curr;
        else if(val < curr->val) curr = curr->left;
        else curr = curr->right;
    }
    return nullptr;
}