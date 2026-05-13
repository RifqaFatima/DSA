int TotalNodes(Node* root){
    if(root==NULL) return 0;
    else return 1+TotalNodes(root->left)+TotalNodes(root->right);
}

int sumOfAllNodes(Node* root){
    if(root==NULL) return 0;
    else return root->data+ sumOfAllNodes(root->left)+ sumOfAllNodes(root->right);
}

int countleaf(Node* root){
    if(root==NULL) return 0;
    if(!root->right && !root->left) return 1;
    return countleaf(root->left)+countleaf(root->right)
}

int countNonLeaf(Node* root){
    if(root==NULL) return 0;
    if(!root->right && !root->left) return 0;
    return 1+countNonLeaf(root->left) + countNonLeaf(root->right);
}

int height(Node* root){
    if(root==NULL) return -1;
    return 1+ max(height(root->left), height(root->right));
}

bool isIdentical(Node* r1, Node* r2){
    if(r1==NULL && r2==NULL) return 1;
    else if((!r1 && r2) || (r1 && !r2))return 0;
    else if(r1->data!=r2->data) return 0;
    else{
        return isIdentical(r1->left, r2->left) && isIdentical(r1->right, r2->right);
    }
}

void mirror(Node* root){
    if(!root) return;
    
    Node* temp = root->right;
    root->right = root->left;
    root->left = temp;
    
    mirror(root->left);
    mirror(root->right);
}

----***----***----***---------***----***----***---------***----***----***---------***----***----***-----
//BALANCED
int checkBalance(Node* root) {
    if (root == NULL) return 0;

    int leftHeight = checkBalance(root->left);
    if (leftHeight == -1) return -1; // left subtree not balanced

    int rightHeight = checkBalance(root->right);
    if (rightHeight == -1) return -1; // right subtree not balanced

    if (abs(leftHeight - rightHeight) > 1) return -1; // current node not balanced

    return 1 + max(leftHeight, rightHeight); // return height
}

// Main checker function
bool isBalanced(Node* root) {
    return checkBalance(root) != -1;
}

----***----***----***---------***----***----***---------***----***----***---------***----***----***---------***----***----***-----
//COUSIN?
//same level, different parent
bool parent(Node* root, char a, char b){
    if(!root) return 0;
    
    if(root->left && root->right){
        if(root->left->data ==a && root->right->data ==b) return 1;
        if(root->left->data ==b && root->right->data ==a) return 1;
    }
    
    return parent(root->left, a, b)||parent(root->right, a, b);
}

bool isCousin(Node*root, char a, char b, int num){
    Queue q(num);
    q.enqueue(root);
    int l1=-1, l2=-1;
    int lvl=0;
    while(!q.empty()){
        int n = q.size;
        while(n--){
            Node* temp = q.dequeue();
            if(temp->data == a){
                l1 = lvl;
            }
            if(temp->data == b){
                l2 = lvl;
            }
            if(temp->left){
                q.enqueue(temp->left);
            }
            if(temp->right){
                q.enqueue(temp->right);
            }
        }
        lvl++;
        if(l1!=l2) return 0;
        if(l1!=-1) break;
    }
    
    return !parent(root, a, b);
}


