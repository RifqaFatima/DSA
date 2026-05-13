#include <iostream>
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
    Node**arr;
    int size, front, rear, capacity;
    
    Queue(int cap){
        capacity = cap;
        arr = new Node*[cap];
        size=front=rear=0;
    }
    
    void enqueue(Node* val){
        if(size==capacity){
            cout<<"overflow\n";
        }else{
            arr[rear] = val;
            rear = (rear+1)%capacity;
            size++;
        }
    }
    
    Node* dequeue(){
        if(size==0){
            cout<<"underflow";
            return nullptr;
        }else{
            Node* temp = arr[front];
            front=(front+1)%capacity;
            size--;
            return temp;
        }
    }
    
    bool empty(){
        return size==0;
    }
    
};

class IntQueue {
public:
    int* arr;
    int size, front, rear, capacity;

    IntQueue(int cap) {
        capacity = cap;
        arr = new int[cap];
        size = front = rear = 0;
    }

    void enqueue(int val) {
        if (size == capacity) {
            cout << "Int queue overflow\n";
            return;
        }
        arr[rear] = val;
        rear = (rear + 1) % capacity;
        size++;
    }

    int dequeue() {
        if (size == 0) {
            cout << "Int queue underflow\n";
            return -1;
        }
        int temp = arr[front];
        front = (front + 1) % capacity;
        size--;
        return temp;
    }

    bool empty() {
        return size == 0;
    }
};


Node* createBT(char a[], int n){
    if(n==0 || a[0]=='\0') return NULL;
    
    Node* root = new Node(a[0]);
    Queue q(n);
    q.enqueue(root);
    
    int i =1;
    while(i<n && !q.empty()){
        Node* curr = q.dequeue();
        
        //left child
        if(i<n && a[i]!='\0'){
            curr->left = new Node(a[i]);
            q.enqueue(curr->left);
        }
        
        i++;
        
        //right child
        if(i<n && a[i]!='\0'){
            curr->right = new Node(a[i]);
            q.enqueue(curr->right);
        }
        
        i++;
    }
    return root;
    
}
void Find(Node*root, int pos, int&l, int&r){
    if(!root) return;
    
    l = min(l,pos);
    r=max(r,pos);
    Find(root->left, pos-1, l, r);
    Find(root->right, pos+1, l, r);
}

void topView(Node* root, int n){
    int l=0, r=0;
    Find(root, 0, l, r);
    char ans[r-l+1];
    bool filled[r-l+1] ={0} ;
    
    Queue q(n);
    IntQueue index(n);//int Queue
    
    q.enqueue(root);
    index.enqueue(-1*l);
    while(!q.empty()){
        Node* temp = q.dequeue();
        int pos = index.dequeue();
        
        if(!filled[pos]){
            filled[pos] =1;
            ans[pos]=temp->data;
        }
        
        if(temp->left){
            q.enqueue(temp->left);
            index.enqueue(pos-1);
        }
        if(temp->right){
            q.enqueue(temp->right);
            index.enqueue(pos+1);
        }
    }
    
    for(int i=0; i<n; i++){
        cout<<ans[i]<<" ";
    }
    
}
int main()
{
    char arr[]={'A','B','C','F','G','D','E'};
    
    int n=sizeof(arr)/sizeof(arr[0]);
    Node* root = createBT(arr, n);
    topView(root, n);
    

    return 0;
}