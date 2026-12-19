#include<unordered_map>
#include<vector>
using namespace std;

//Leetcode 105. Construct Binary Tree from Preorder and Inorder Traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    int n = inorder.size();
    TreeNode* root = new TreeNode(preorder[0]);
    TreeNode* curr = root;
    
    unordered_map<int, int> mp; //value, index in inorder
    for(int i = 0; i < n; ++i){
        mp[inorder[i]] = i;
    }

    for(int i = 1; i < n; ++i){
        if(mp[preorder[i]] < mp[curr->val]){    //it is the left of curr
            curr->left = new TreeNode(preorder[i]);
            continue;
        }
        if(mp[preorder[i]] > mp[curr->val]){
            curr->right = new TreeNode(preorder[i]);
            curr = curr->left;
        }
    }
}
//iterate through preorder, the element after the current is left if in inorder, its index is less than current
