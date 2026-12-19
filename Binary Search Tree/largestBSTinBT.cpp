#include<climits>
#include<vector>
#include<algorithm>
#include<iostream>
using namespace std;

//Largest BST in a Binary Tree

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
};

//inorder traversal, go over the result and check the longest subarray that is strictly increasing

//using this struct to avoid using vector which would be heap allocated and slow
struct NodeValue{
    int minValue;
    int maxValue;
    int maxSize;

    NodeValue(int mn, int mx, int size): 
    minValue(mn), maxValue(mx), maxSize(size){}
};

NodeValue preorder(TreeNode* root){
    if(!root){
        return NodeValue(INT_MAX, INT_MIN, 0);
    }

    NodeValue left = preorder(root->left);
    NodeValue right = preorder(root->right);

    if(root->val > left.maxValue && root->val < right.minValue){
        int newSize = left.maxSize + right.maxSize + 1;
        int newMin = min(root->val, left.minValue);         //we need to use min, max for when root is leaf node, left, right will have INT_MAX, INT_MIN as max, min values
        int newMax = max(root->val, right.maxValue);
        
        return NodeValue(newMin, newMax, newSize);    
    }

    return NodeValue(INT_MIN, INT_MAX, max(left.maxSize, right.maxSize));
}

int largestBST(TreeNode* root){
    NodeValue n = preorder(root);
    return n.maxSize;
}