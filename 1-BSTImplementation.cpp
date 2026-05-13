#include<iostream>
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

Node* insert(Node* root, int target){
    if(!root){
        Node* temp = new Node(target);
        return temp;
    }
    //check duplicates
    if(target==root->val){
        cout<<"Duplicate value of "<<target<<" not allowed"<<endl;
        return root;
    }

    if(target < root->val){
        root->left = insert(root->left, target);
    }
   
    else{
        root->right = insert(root->right, target);
    }
    return root;
}

bool search(Node* root, int target){
    if(!root){
        return 0;
    }
    if(root->val==target) return 1;
    if(root->val > target){
        return search(root->left, target);
    }
    else{
        return search(root->right, target);
    }


}

void inorder(Node* root){
    if(!root) return;
    inorder(root->left);
    cout<<root->val<<" ";
    inorder(root->right);
}

Node* searchAndInsert(Node* root, int target){
    if(!root){
        cout<<"Value not found. Updating the BST with not found value."<<endl;
        return new Node(target);
    }
    if(root->val==target){
        cout<<"Value found"<<endl;
        return root;
    }
    if(root->val > target){
        root->left = searchAndInsert(root->left, target);
    }
    else{
        root->right = searchAndInsert(root->right, target);
    }
    return root;
}

Node* deleteNode(Node* root, int target){
    if(!root) return NULL;
    //Search
    if(root->val > target){
        root->left = deleteNode(root->left, target);
        return root;
    }
    else if(root->val < target){
        root->right = deleteNode(root->right, target);
        return root;
    }
    //element found
    else{
        //Leaf node
        if(!root->left && !root->right){
            delete root;
            return NULL;
        }
        //One child
        else if(!root->right){
            Node* temp = root->left;
            delete root;
            return temp;
        }

        else if(!root->left){
            Node* temp = root->right;
            delete root;
            return temp;
        }
        //Two children
        else{
            //Find rightmost element in LST of root
            Node* child = root->left;
            Node* parent = root;
            while(child->right){
                parent = child;
                child=child->right;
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


int main(){
    //suppose an array of values is taken as input.
    cout<<"How many values do you want to insert in the BST?"<<endl;
    int n;
    cin>>n;

    int arr[n];
    cout<<"Enter them: "<<endl;
    for(int i = 0; i<n; i++){
        cin>>arr[i];
    }

    Node* root = NULL;
    for(int i=0; i<n; i++){
        root = insert(root, arr[i]);
    }

    inorder(root);
    root = deleteNode(root, 20);
    cout<<endl;
    inorder(root);


}