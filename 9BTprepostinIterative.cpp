//preorder ==> N-L-R 
// STACK MEIN DAALO N-R-L

class Stack{
    public:
    Node**arr;
    int top;
    int capacity;
    
    Stack(int c){
        arr = new Node*[c];
        top =-1;
        capacity =c;
    }
    
    void push(Node* val){
        if(top==capacity-1){
            cout<<"overflow\n";
        }else{
            arr[++top] = val;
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

void preorderIterative(Node* root, int n){
    Stack st(n);
    st.push(root);
    
    while(!st.isEmpty()){
        Node* temp = st.pop();
        cout<<temp->data<<" ";
        
        if(temp->right){
            st.push(temp->right);
        }
        
        if(temp->left){
            st.push(temp->left);
        }
    }
}

//POSTORDER ==> L-R-N
//WHICH IS REVERSE OF N-R-L 
// TOH STACK MEIN DAALO AS N-L-R TO GET N-R-L AND THEN REVRSE IT

void postorderIterative(Node* root, int n){
   if(!root) return;
   
   Stack st(n);
   char* result = new char[n]; //to store traversal result;
   int idx = 0;
   
   st.push(root);
   
   while(!st.isEmpty()){
       Node*temp = st.pop();
       result[idx++] = temp->data;
       
       if (temp->left) {
            st.push(temp->left);
        }
        if (temp->right) {
            st.push(temp->right);
        }
   }
   
   for(int i=n-1; i>=0; i--){
       cout<<result[i]<<" ";
   }
   
   delete[] result;
}


//INORDER ==> L-N-R
void iterativeInorder(Node* root, int n){
    Stack st(n);
    Node*curr = root;
    
    while(!st.isEmpty() || curr!=nullptr){
        
        while(curr!=nullptr){
            st.push(curr);
            curr=curr->left;
        }
        
        curr = st.pop();
        cout<<curr->data<<" ";
        curr = curr->right;
    }
    
}
