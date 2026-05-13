#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    int height;
    Node *left;
    Node *right;

    Node(int value){
        data = value;
        height = 1;
        left = right = NULL;
    }
};

int getHeight(Node* root){
    if(!root) 
    return 0;

    return root->height;
};

int getBalance(Node* root){
    return getHeight(root->left)-getHeight(root->right);
};

//Right Rotation
Node* rightRotation(Node* root){

    Node* child = root->left;
    Node* childRight = child->right;

    child->right = root;
    root->left = childRight;

    //update the height
    root->height = 1+max(getHeight(root->left), getHeight(root->right));
    child->height = 1+max(getHeight(child->left), getHeight(child->right));

    return child;
};

Node* leftRotation(Node* root){

    Node* child = root->right;
    Node* childLeft = child->left;

    child->left = root;
    root->right = childLeft;

    //Update HEIGHT
    root->height = 1+max(getHeight(root->left), getHeight(root->right));
    child->height = 1+max(getHeight(child->left), getHeight(child->right));
    
    return child;
};

Node* insert(Node* root, int key){

    //Doesnt exist 
    if(!root){
        return new Node(key);
    }

    //Exists
    if(key < root->data){//Left
        root->left = insert(root->left, key);
    } 
    else if(key > root->data){
        root->right = insert(root->right, key);
    }
    else{
        return root; //Duplicates are not allowed
    }

    //Update Height
    root->height = 1+ max(getHeight(root->left), getHeight(root->right));

    //Balancing Check
    int balance = getBalance(root);

    //LL case
    if(balance>1 && key< root->left->data){
        return rightRotation(root);
    }
    //RR case
    else if(balance<-1 && key>root->right->data){
        return leftRotation(root);
    }
    //LR case
    else if(balance > 1 && key > root->left->data){
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    //RL case
    else if(balance <-1 && key < root->right->data){
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }
    //no unbalancing
    else{
        return root;

    }

}

void preorder(Node* root){
    if(!root) 
    return;

    cout<<root->data<<" ";
    preorder(root->left);
    preorder(root->right);

}

void inorder(Node* root){
    if(!root) 
    return;

    inorder(root->left);
    cout<<root->data<<" ";
    inorder(root->right);
}

Node* deleteNode(Node* root, int key){

    if(!root)
    return NULL;

    if(key < root->data){
        root->left=deleteNode(root->left, key);
    }
    else if(key > root->data){
        root->right = deleteNode(root->right, key);
    }
    else{
        //LEAF
        if(!root->left && !root->right){
            delete root;
            return NULL;
        }
        //ONLY ONE CHILD EXISTS
        else if(root->left&&!root->right){
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else if(root->right&&!root->left){
            Node* temp = root->right;
            delete root;
            return temp;
        }
        //BOTH CHILDREN EXIST
        else{
            Node* curr = root->right;
            while(curr->left){
                curr = curr->left;
            }
            root->data = curr->data;
            root->right = deleteNode(root->right, curr->data);

        }

    }

    //update height
    root->height = 1+max(getHeight(root->left), getHeight(root->right));

    //check the balance
    int balance = getBalance(root);

    //left side
    if(balance > 1){
        //LL CASE
        if(getBalance(root->left)>=0)
        return rightRotation(root);
        //LR
        else{
            root->left = leftRotation(root->left);
            return rightRotation(root);
        }
    }

    //right side
    else if(balance<-1){
        //RR
        if(getBalance(root->right)<=0)
        return leftRotation(root);
        //RL
        else{
            root->right = rightRotation(root->right);
            return leftRotation(root);
        }

    }
    else 
    return root;  
}

int main(){

    //Duplicate elements not allowed

    Node* root = NULL;
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 50);
    root = insert(root, 70);
    root = insert(root, 5);
    root = insert(root, 100);
    root = insert(root, 95);

    cout<<"preorder: "<<endl;
    preorder(root);
    cout<<endl;

    cout<<"inorder: "<<endl;
    inorder(root);


}