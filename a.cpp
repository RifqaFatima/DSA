#include<iostream>
#include<vector>
#include<queue>
using namespace std;

class Node{
    public:
    int value;
    Node* left;
    Node* right;
    Node(int data){
        value = data;
        this->right=NULL;
        this->left = NULL;
    }
};

Node* insert(Node* root, int val){
    if(!root){
        Node* temp = new Node(val);
        return temp;
    }
    //check duplicates
    if(val == root->value){
        cout<<"duplicate value of "<<val<<" not allowed"<<endl;
        return root;
    }
    if(val < root->value){
        root->left = insert(root->left, val);
    }
    else{
        root->right = insert(root->right, val);
    }
    return root;
}

bool search(Node* root, int target){
    if(!root) return 0;
    if(root->value==target) return 1;
    else if(root->value < target){
        return search(root->right, target);
    }else{
        return search(root->left, target);
    }
}

void inorder(Node* root){
    if(!root) return;
    inorder(root->left);
    cout<<root->value<<" ";
    inorder(root->right);
}

Node* searchANDinsert(Node* root, int target){
    if(!root){
        cout<<"value not found. Updating BST with not found value"<<endl;
        return new Node(target);
    }
    if(root->value == target){
        cout<<"value found"<<endl;
        return root;
    }else if(root->value < target){
        root->right = searchANDinsert(root->right, target);

    }else{
        root->left = searchANDinsert(root->left, target);
    }
    return root;
}

Node* deleteNode(Node* root, int target){
    if(!root) return NULL;
    //search
    if(target < root->value){
        root->left = deleteNode(root->left, target);
        return root;
    }

    else if(target > root->value){
        root->right = deleteNode(root->right, target);
        return root;
    }

    else{//Node found
        
        //Case 1: leaf node
        if(!root->left && !root->right){
            delete root;
            return NULL;
        }

        //Case 2: one child
        else if(!root->right){
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else if(!root->left){
            Node* temp= root->right;
            delete root;
            return temp;
        }

        //Case3: both children exist
        else{
            //find the rightmost ele in LST of node to be deleted
            Node* child = root->left;
            Node* parent = root;
            while(child->right){
                parent = child;
                child = child->right;
            }
            if(parent!=root){
                parent->right = child->left;
                child->left = root->left;
                child->right = root->right;
                delete root;
                return child;
            }
            if(parent==root){
                child->right = root->right;
                delete root;
                return child;
            }
        }
    }
}

int levels(Node* root){
    if(!root) return 0;
    return 1+max(levels(root->left), levels(root->right));
}
//LEVEL ORDER TRAVERSAL

void lOrder(Node* root, vector<vector<int>>& ans, int level){
    if(!root) return;
    ans[level].push_back(root->value);
    lOrder(root->left, ans, level+1);
    lOrder(root->right, ans, level+1);
}
vector<vector<int>> levelOrder(Node* root){
    //find number of levels
    int n = levels(root);
    vector<vector<int>> ans(n);
    lOrder(root, ans, 0);

}

//LEVEL ORDER USING QUEUE

vector<int> BFS(Node* root){

    queue<Node*> q;
    q.push(root);
    vector<int> ans;
    Node* temp;
    while(!q.empty()){
        temp = q.front();
        q.pop();
        ans.push_back(temp->value);
        if(temp->left) q.push(temp->left);
        if(temp->right) q.push(temp->right);
    }

    return ans;
}
//size of bt
int getSize(Node* root){
    if(!root) return 0;
    return 1+ getSize(root->left) + getSize(root->right);
}

//sum of all nodes
int total(Node* root){
    if(!root) return 0;
    return root->value + total(root->left) +total(root->right);
}

//count leaves in BT
int countLeaf(Node* root){

    if(!root) return 0;

    if(!root->left && !root->right)
    return 1;

    return(countLeaf(root->left) + countLeaf(root->right));
}

int countNonLeaf(Node* root){
    if(!root) return 0;

    if(!root->right && !root->left) return 0;
    return 1+countNonLeaf(root->left)+countLeaf(root->right);
}

//Height of BT
int heightBT(Node* root){

    if(!root) return -1;

    int leftHeight = heightBT(root->left);
    int rightHeight = heightBT(root->right);
    return 1+max(leftHeight, rightHeight) ;

}
int main(){
    //suppose you have an array of numbers you want to input
    cout<<"How many numbers do you want to give as input in BST?"<<endl;
    int n;
    cin>>n;

    cout<<"Enter them: "<<endl;
    int arr[n];
    for(int i = 0; i<n; i++){
        cin>>arr[i];
    }

    Node* root = NULL;
    for(int i = 0; i<n; i++){
        root = insert(root, arr[i]);
    }
    inorder(root);



}