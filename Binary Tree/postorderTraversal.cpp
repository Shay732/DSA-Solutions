#include<vector>
#include<stack>
#include<algorithm>
using namespace std;

//Leetcode 145. Binary Tree Postorder Traversal
//O(n), O(h) where h is max depth, n is number of nodes

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//Recursion
void traversse(TreeNode* root, vector<int>& res){
    if(!root) return;
    traversse(root->left, res);
    traversse(root->right, res);
    res.push_back(root->val);
}
vector<int> PostorderTraversal(TreeNode* root) {
    vector<int> res;
    traversse(root, res);
    return res;
}

//Iteration

//postorder is left, right, root
//this is simply the reverse of root, right, left
//ie preorder deep diving right instead of left first
vector<int> postorderTraversal(TreeNode* root) {
    if(!root) return {};
    vector<int> res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* curr = st.top();
        res.push_back(curr->val);
        st.pop();
        if (curr->left)
            st.push(curr->left); // left pushed first so that right is on
                                    // top
        if (curr->right)
            st.push(curr->right);
    }
    reverse(res.begin(), res.end());
    return res;
}

//going in the left -> right order
vector<int> postOrderTraversal(TreeNode* root){
    vector<int> res;
    stack<TreeNode*> st;
    TreeNode* curr = root;
    TreeNode* lastSeen = nullptr;
    while(curr || !st.empty()){
        while(curr){
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();    //leftmost
        if(!curr->right || lastSeen == curr->right){
            res.push_back(curr->val);
            st.pop();
            lastSeen = curr;
            curr = nullptr;
        }
        else{
            curr = curr->right;
        }
    }
    return res;
}

int main(){
    return 0;
}