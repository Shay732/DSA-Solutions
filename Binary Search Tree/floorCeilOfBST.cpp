#include<iostream>
#include<vector>
using namespace std;

//Floor and Ceil in a BST

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(h), O(1)
vector<int> floorCeilOfBST(TreeNode* root,int key){
    TreeNode* curr = root;
    int firstGreater = -1;
    int firstSmaller = -1;
    while(curr){
        if(curr->val == key) return {key, key};
        else if(curr->val > key){
            firstGreater = curr->val;
            curr = curr->left;
        }
        else{
            firstSmaller = curr->val;
            curr = curr->right;
        }
    }
    return {firstSmaller, firstGreater};
}

int main(){
    TreeNode* A = new TreeNode(8);
    TreeNode* B = new TreeNode(4);
    TreeNode* C = new TreeNode(12);
    TreeNode* D = new TreeNode(2);
    TreeNode* E = new TreeNode(6);
    TreeNode* F = new TreeNode(10);
    TreeNode* G = new TreeNode(13);
    TreeNode* H = new TreeNode(1);
    TreeNode* I = new TreeNode(3);
    TreeNode* J = new TreeNode(5);
    TreeNode* K = new TreeNode(7);
    TreeNode* L = new TreeNode(14);

    A->left = B; A->right = C;
    B->left = D; B->right = E;
    C->left = F; C->right = G;
    D->left = H; D->right = I;
    E->left = J; E->right = K;
    G->right = L;

    vector<int> a = floorCeilOfBST(A, 9);
    for(int i: a){
        cout<<i<<" ";
    }
    cout<<endl;
}