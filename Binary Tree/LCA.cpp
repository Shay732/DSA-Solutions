#include<vector>
#include<iostream>
#include<unordered_set>
#include<algorithm>
using namespace std;

//Leetcode 236. Lowest Common Ancestor of a Binary Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//O(n), O(h)
//only one ancestor for each per row, find the common ancestor with the highest row value
bool find(TreeNode* node, int a, vector<TreeNode*>& res){
    if(!node) return 0;

    if(node->val == a){
        res.push_back(node);
        return 1;
    }

    bool left = find(node->left, a, res);
    if(left){
        res.push_back(node);
        return 1;
    }

    bool right = find(node->right, a, res);
    if(right){
        res.push_back(node);
        return 1;
    }

    return 0;
}
vector<TreeNode*> allAncestors(TreeNode* node, int a){
    vector<TreeNode*> ancestors;
    bool found = find(node, a, ancestors);
    return ancestors;
}
// ancestors will be a vector with all the ancestors of node starting from the node, ending at root
// one ancestor from each row => the row number is (n-i) with root at row no. 1
TreeNode* LowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    vector<TreeNode*> ancestorsP = allAncestors(root, p->val);
    vector<TreeNode*> ancestorsQ = allAncestors(root, q->val);
    //start from the back of the vectors and keep moving until 
    //either one of the vectors ends or we find different elements
    int pn = ancestorsP.size();
    int qn = ancestorsQ.size();
    int mn = min(qn, pn);
    TreeNode* lastcommon = root;
    for(int row = 2; row <= mn; ++row){
        if(ancestorsP[pn - row] == ancestorsQ[qn - row]){
            lastcommon = ancestorsP[pn-row];
        }
        else break;
    }
    return lastcommon;
}


// O(n), O(h)
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (!root || root == p || root == q)
        return root;

    TreeNode* left = lowestCommonAncestor(root->left, p, q);
    TreeNode* right = lowestCommonAncestor(root->right, p, q);
    
    if (left && right)
        return root;
    
    if(left) return left;
    return right;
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


    vector<TreeNode*> a = allAncestors(A, F->val);
    vector<TreeNode*> b = allAncestors(A, M->val);
    for(TreeNode* t: a){
        cout<<t->val<<" ";
    }
    cout<<endl;
    for(TreeNode* t: b){
        cout<<t->val<<" ";
    }
    cout<<endl;
    TreeNode* node = lowestCommonAncestor(A, F, M);
    cout<<node->val;
    return 0;
}
