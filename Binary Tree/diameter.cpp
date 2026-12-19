#include<iostream>
#include<algorithm>
using namespace std;

//Leetcode 

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//max path length through any node is the max depth on its left + max depth on its right
//Calculate the max path length through each node and find the maximum of all such paths
//O(n^2), O(h)
int maxDepth(TreeNode* root){
    if(!root) return 0;
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
}
int maxLength(TreeNode* root){          //max length of a path passing through a node
    return maxDepth(root->left) + maxDepth(root->right);
}
int TreeDiameter(TreeNode* root){
    if(!root) return 0;
    int currentDiameter = maxLength(root);
    int leftDiameter = TreeDiameter(root->left);
    int rightDiameter = TreeDiameter(root->right);
    return max(currentDiameter, max(leftDiameter, rightDiameter));
}

//O(n), O(h)
int checkHeight(TreeNode* root, int& maxDiam){      //maxDiam will keep getting updated
    if(!root) return 0;
    
    int leftHeight = checkHeight(root->left, maxDiam);
    int rightHeight = checkHeight(root->right, maxDiam);
    
    maxDiam = max(maxDiam, leftHeight + rightHeight);

    return 1 + max(leftHeight, rightHeight);
}
int treeDiameter(TreeNode* root){
    int maxDiam = 0;
    int h = checkHeight(root, maxDiam);
    return maxDiam;
}

int main(){
    return 0;
}