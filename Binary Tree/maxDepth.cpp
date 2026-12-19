#include<iostream>
#include<stack>
#include<queue>
#include<algorithm>
using namespace std;

//Leetcode 104. Maximum Depth of Binary Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(n), O(h)

//max depth is the maximum size of the stack in postorder
int maxDepthDF(TreeNode* root){
    TreeNode* curr = root;
    stack<TreeNode*> st;
    int maxDepth = 0;
    TreeNode* lastseen = nullptr;
    while(curr || !st.empty()){
        while(curr){
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        maxDepth = max(maxDepth, (int)st.size());
        if(!curr->right || lastseen == curr->right){
            st.pop();
            lastseen = curr;
            curr = nullptr;
        }
        else curr = curr->right;
    }
    return maxDepth;
}

//Recursion
int maxDepth(TreeNode* root){
    if(!root) return 0;
    return 1 + max(maxDepth(root->left), maxDepth(root->right));
    //1 for the current root
}

//O(n), O(w)
//number of levels is the depth
int maxDepthBF(TreeNode* root){
    if(!root) return 0;
    queue<TreeNode*> q;
    int count = 0;
    q.push(root);
    while(!q.empty()){
        int levelsize = q.size();
        for(int i = 0; i < levelsize; ++i){
            if(q.front()->left) q.push(q.front()->left);
            if(q.front()->right) q.push(q.front()->right);
            q.pop();
        }
        count++;
    }
    return count;
}


int main(){
    TreeNode* A = new TreeNode(1);
    TreeNode* B = new TreeNode(2);
    TreeNode* C = new TreeNode(3);
    TreeNode* D = new TreeNode(4);
    TreeNode* E = new TreeNode(5);
    TreeNode* F = new TreeNode(6);
    TreeNode* G = new TreeNode(7);
    TreeNode* H = new TreeNode(8);
    TreeNode* I = new TreeNode(9);
    TreeNode* J = new TreeNode(10);
    TreeNode* K = new TreeNode(11);
    TreeNode* L = new TreeNode(12);
    TreeNode* M = new TreeNode(13);
    TreeNode* N = new TreeNode(14);

    A->left = B; A->right = C;
    B->left = D; B->right = E;
    C->left = F; C->right = G;
    D->left = H; D->right = I;
    E->left = J; E->right = K;
    G->left = L;
    L->right = M;
    M->right = N;

    cout<<maxDepthBF(A);
    return 0;
}