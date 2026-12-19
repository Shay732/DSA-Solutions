#include<iostream>
#include<vector>
#include<stack>
using namespace std;

//Preorder, Postorder and Inorder in one traversal

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//travel around the tree, the first time you touch a node, put in preorder, second: inorder, third: post
vector<vector<int>> treeTraversal(TreeNode* root){
    vector<int> pre, in, post;
    if(!root) return{pre, in, post};

    stack<pair<TreeNode*, int>> st;       //node, it's touch count
    st.push({root, 1});

    while(!st.empty()){
        TreeNode* curr = st.top().first;
        if(st.top().second == 1){       //first touch, pre, go left
            pre.push_back(curr->val);
            st.top().second++;
            if(curr->left) {
                st.push({curr->left, 1});
            }
        }
        else if(st.top().second == 2){
            in.push_back(curr->val);
            st.top().second++;
            if(curr->right){
                st.push({curr->right, 1});
            }
        }

        else{
            post.push_back(curr->val);
            st.pop();
        }

    }
    return {pre, in, post};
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

    vector<vector<int>> traverse = treeTraversal(A);
    for(vector<int> v: traverse){
        for(int i: v){
            cout<<(char)(i-1+'A')<<" ";
        }
        cout<<endl;
    }

}