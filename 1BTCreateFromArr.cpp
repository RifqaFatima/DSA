#include<iostream>
using namespace std;

//level: no: of edges on the path from the root to that node (root at level 0)
//height: no: of edges on the longest path from that node to the leaf. (root at max ht)

class Node{
    public:
    int data;
    Node* left;
    Node* right;
    Node(int val){
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class Queue{
    public:
    Node** arr; //a ptr to an array of Node* ptrs
    int front,rear,size,capacity;
    
    Queue(int cap){
        arr=new Node*[cap];
        capacity = cap;
        front=0;
        rear=0;
        size=0;
    }
    
    void enqueue(Node* val){
        if(size==capacity){
            cout<<"overflow"<<endl;
        }
        arr[rear] = val;
        rear = (rear+1)%capacity;
        size++;
    }
    
    Node* dequeue(){
        if(isEmpty()){
            cout<<"underflow"<<endl;
            return NULL;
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

Node* buildTreeFromLevelOrder(int arr[], int n){
    if(n==0 || arr[0]==-1) return NULL;
    
    Node* root = new Node(arr[0]);
    Queue q(n);
    q.enqueue(root);
    
    int i=1;
    while(i < n && !q.isEmpty()){
        Node* current = q.dequeue();
        
        //left child
        if(i<n && arr[i]!=-1){
            current->left = new Node(arr[i]);
            q.enqueue(current->left);
        }
        
        i++;
        
        //right child
        if(i<n && arr[i]!=-1){
            current->right = new Node(arr[i]);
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
int main()
{
    int arr[]= {1,2,3,-1,-1, 4,5};
    int n = sizeof(arr)/sizeof(arr[0]);
    
    Node* root = buildTreeFromLevelOrder(arr,n);
    
    cout<<"inorder traversal of the build tree: "<<endl;
    inorder(root);

    return 0;
}


---------------------****************---------------------------------***************-----------------------------



#include<iostream>
using namespace std;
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
    inorder(root);
    
    
}





