#include<stack>
using namespace std;

//Leetcode 173. Binary Search Tree Iterator

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int v): val(v), left(nullptr), right(nullptr){}
};


class BSTIterator {
private:
    //Space O(h)
    stack<TreeNode*> st;    

    //O(h)
    void pushLeft(TreeNode* node){      //pushes the current node and all the nodes going left to the stack
        while(node){
            st.push(node);
            node = node->left;
        }
    }

public:
    //O(h)
    BSTIterator(TreeNode* root){
        pushLeft(root);         //so that the top element is the smallest
    }
    
    //O(1) amortized, O(h) worst case for a single call
    int next() {
        TreeNode* topNode = st.top();
        st.pop();
        if(topNode->right){
            pushLeft(topNode->right);
        }

        return topNode->val;
    }
    
    //O(1)
    bool hasNext() {    //true if right exists or parent exists
        return !st.empty();
    }
};