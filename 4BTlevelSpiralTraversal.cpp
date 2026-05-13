#include<iostream>
using namespace std;

//use two stacks
//MODIFIED SPIRAL FUCNTION??????????????????????????????????//////ZIGZAG
class Node{
    public:
    char data;
    Node* left;
    Node* right;
    
    Node(char c){
        data = c;
        left = nullptr;
        right = nullptr;
        
    }
};

class Queue{
    public:
    Node** arr; //ptr to an array of Node* ptrs
    int front;
    int rear;
    int size;
    int capacity;
    
    Queue(int cap){
        arr = new Node*[cap];
        capacity=cap;
        front = 0;
        rear=0;
        size=0;
    }
    
    void enqueue(Node* val){
        if(size==capacity){
            cout<<"overflow\n";
        }
        arr[rear] = val;
        rear=(rear+1)%capacity;
        size++;
    }
    
    Node* dequeue(){
        if(size==0){
            cout<<"underflow\n";
        }
        Node* temp = arr[front];
        front = (front+1)%capacity;
        size--;
        return temp;
    }
    
    bool isEmpty(){
        return size==0;
    }
};

class Stack{
    public:
    Node** arr;
    int top;
    int capacity;
    
    Stack(int cap){
        arr = new Node*[cap];
        capacity = cap;
        top = -1;
    }
    
    void push(Node* val){
        if(top==capacity-1){
            cout<<"stack overflow";
        }else{
            arr[++top]=val;
        }
    }
    
    Node* pop(){
        if(top==-1){
            cout<<"stack underflow";
            return nullptr;
        }
        return arr[top--];
    }
    
    bool isEmpty(){
        return top==-1;
    }
    
};

void spiralLvlTraversal(Node* root,int n){
    if(!root) return;
    
    Stack s1(n); //LtoR
    Stack s2(n); //RtoL
    
    s1.push(root);
    
    while(!s1.isEmpty() || !s2.isEmpty()){
        //print nodes in s1 LtoR
        while(!s1.isEmpty()){
            Node* curr = s1.pop();
            cout<<curr->data<<" ";
            
            if(curr->left){
                s2.push(curr->left);
            }
            if(curr->right){
                s2.push(curr->right);
            }
        }
        
        while(!s2.isEmpty()){
            Node* curr = s2.pop();
            cout<<curr->data<<" ";
            
            if(curr->right){
                s1.push(curr->right);
            }
            if(curr->left){
                s1.push(curr->left);
            }
        }
    }
}

Node* createBT(char a[], int n){
    if(n==0 || a[0]=='\0') return NULL;
     
    Node* root = new Node(a[0]);
    Queue q(n);
    q.enqueue(root);
    
    int i=1;
    while( i<n && !q.isEmpty()){
        Node* current = q.dequeue();
        
        //left child
        if(i<n && a[i]!='\0'){
            current->left = new Node(a[i]);
            q.enqueue(current->left);
        }
        
        i++;
        
        if(i<n && a[i]!='\0'){
            current->right = new Node(a[i]);
            q.enqueue(current->right);
        }
        
        i++;
    }
    return root;
    
}

void inorder(Node* root){
    if(root==NULL) return;
    inorder(root->left);
    cout<<root->data;
    inorder(root->right);
    
}



int main(){
    char arr[] = {'A','B','C','\0', '\0','D','E'};
    int n = sizeof(arr)/sizeof(arr[0]);
    
    Node* root = createBT(arr,n);
    spiralLvlTraversal(root,n); 
    
}
 