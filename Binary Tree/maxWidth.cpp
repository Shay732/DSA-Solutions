#include<queue>
#include<iostream>
using namespace std;

//Leetcode 662. Maximum Width of Binary Tree

struct TreeNode{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

//Go level by level, see the columns of the ends

int widthOfBinaryTree(TreeNode* root) {
    queue<pair<TreeNode*, int>> q;          //{node, col}
    q.push({root, 0});      //root col == 0
    int maxWidth = 1;
    int row = 0;
    while(!q.empty()){
        int width = q.back().second - q.front().second + 1;
        maxWidth = max(maxWidth, width);
        int levelSize = q.size();
        for(int i = 0; i < levelSize; ++i){
            TreeNode* curr = q.front().first;
            long long currCol = q.front().second;
            q.pop();

            if(curr->left){
                q.push({curr->left, currCol * 2});
            }

            if(curr->right){
                q.push({curr->right, currCol * 2 + 1});
            }
        }
        row++;
    }
    return maxWidth;
}


//Using normal indexing for columns:
//a == q.back().second, b == q.front().second, r == row
//This fails when the columns right next to extremes have exactly one value(instead of 0 or 2); the indexing system is flawed, we lose information
//use heap indexing instead
int calcWidth(int a, int b, int r){
    if(a == r && b == -r) return 1<<r;
    int width = (1<<r);
    int missingA = (r-a)/2;
    int missingB = (r+b)/2;
    if(missingA){
        width--; missingA--;
    }
    if(missingB){
        width--; missingB--;
    }
    width -= missingA + missingA + missingB + missingB;
    return width;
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
    // C->left = F; 
    // C->right = G;
    // D->left = H; D->right = I;
    // E->left = J; E->right = K;
    // G->left = L;
    // L->right = M;
    // M->right = N;
    cout<<"MM: "<<calcWidth(0, -2, 2)<<endl;
    cout<<widthOfBinaryTree(A);
    return 0;
}