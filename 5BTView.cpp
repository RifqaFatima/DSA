//LEFT VIEW
void leftView(Node* root, int num){
    Queue q(num);
    q.enqueue(root);
    
    while(!q.empty()){
        int n = q.size;
        cout<<q.arr[q.front]->data<<" ";
        
        while(n--){
            Node* curr = q.dequeue();
            
            if(curr->left){
                q.enqueue(curr->left);
            }
            if(curr->right){
                q.enqueue(curr->right);
            }
        }
    }
}

//RIGHT VIEW
void rightView(Node* root, int num){
    Queue q(num);
    q.enqueue(root);
    
    while(!q.empty()){
        int n = q.size;
        
        while(n--){
            Node* curr = q.dequeue();
            if(n==0){
                cout<<curr->data;
            }
            
            if(curr->left){
                q.enqueue(curr->left);
            }
            if(curr->right){
                q.enqueue(curr->right);
            }
        }
    }
}
