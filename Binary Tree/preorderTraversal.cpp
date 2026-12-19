#include<vector>
#include<stack>
using namespace std;

//Leetcode 144. Binary Tree Preorder Traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(n), O(h)

//Recursion
void traverse(TreeNode* root, vector<int>& res){
    if(!root) return;

    res.push_back(root->val);
    traverse(root->left, res);
    traverse(root->right, res);
}

vector<int> preorderTraversal(TreeNode* root) {
    vector<int> res;
    traverse(root, res);
    return res;
}

//Iteratiion
vector<int> PreorderTraversal(TreeNode* root){
    vector<int> res;
    stack<TreeNode*> st;
    TreeNode* curr = root;
    while(!st.empty() || curr){
        while(curr){
            st.push(curr);
            res.push_back(curr->val);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        curr = curr->right;
    }
    return res;
}

//OR
vector<int> preorderTraversaL(TreeNode* root){
    vector<int> res;
    stack<TreeNode*> st;
    st.push(root);
    while(!st.empty()){
        TreeNode* curr = st.top();
        st.pop();
        res.push_back(curr->val);
        if(curr->right) st.push(curr->right);
        if(curr->left) st.push(curr->left);
    }
}