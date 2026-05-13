#include<iostream>
#include<vector>
using namespace std;

class Node{
    public:
    int val;
    Node* right;
    Node* left;
    Node(int val){
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }
};

Node* inorderBST(int inorder[], int start, int end){
    if(start>end){
        return NULL;
    }

    int mid = (start+end)/2;
    Node* root = new Node(inorder[mid]);
    root->left = inorderBST(inorder, start, mid-1);
    root->right = inorderBST(inorder, mid+1, end);
    return root;

}

Node* preorderBST(vector<int>& pre, int& index, int lo, int hi){
    if(index==pre.size() || pre[index]<lo || pre[index]>hi){
        return NULL;
    }

    //N->L->R
    Node* root= new Node(pre[index++]);
    root->left = preorderBST(pre, index, lo, root->val);
    root->right = preorderBST(pre, index,root->val, hi);
    return root;

}

int main(){
    vector<int> pre ={10,5,1,7,40,20};

    preorderBST(pre, 0, INT_MIN, INT_MAX)
    Node* root = preorderBST(pre, index, INT_MIN, INT_MAX);

    
}