//LCA of 2 nodes n1 and n2
// root se start. if both values less than root, go root->left.
//one you come across a node where if n1 ki value is greater the n2 ki value is lower than node ya vice cersa,path diverge
//That is the LCA
Node* LCA(Node *root, int n1, int n2){
    if(!root)
    return NULL;
    if(root->data > n1 && root->data > n2){
        return LCA(root->left, n1, n2);
    }
    if(root->data < n1 && root->data < n2){
        return LCA(root->right, n1, n2);
    }else return root;
}

//print the BST VALUES IN RANGE: N1 AND N2
void printBstRange(Node* root, int a, int b){
   
    if(!root) return;
    printBstRange(root->left, a, b);
    if(root->data>a && root->data < b)
    cout<<root->data;
    printBstRange(root->right, a, b);
    
}

void printBstRange(Node* root, int a, int b){
    if(!root) return;

    if(root->data > a)
        printBstRange(root->left, a, b);

    if(root->data >= a && root->data <= b)
        cout << root->data << " ";

    if(root->data < b)
        printBstRange(root->right, a, b);
}
//ORRRR
void printBstRange(Node* root, int a, int b){

    if(!root) return;

    if(root-> data > a && root->data > b){
        printBstRange(root->left, a, b);
    }
    else if(root-> data < a && root->data < b){
        printBstRange(root->right, a, b);
    }
    else{
        printBstRange(root->left, a, b);
        cout<<root->data<<" ";
        printBstRange(root->right, a, b);

    }
}

//CHECK WHETEHR BST CONTAINS DEAD END?

bool deadEnd(Node* root, int lower, int upper){
    
    if(!root) return 0;
    if(!root->left && !root->right){
        if(root->data - lower==1 && upper - root->data==1){
            return 1; //dead end found;
        }else{
            return 0;
        }
    }
    return deadEnd(root->left, lower, root->data)||(root->right, root->data, upper);
}

bool isDead(Node* root){
    return deadEnd(root, 0, INT_MAX);
}

//COMMON NODE IN TWO BSTS
void printCommonNodes(Node* root1, Node* root2, int n1, int n2){
    
    int* arr1 = new int[n1];
    int* arr2 = new int[n2];
    
    int index1=0, index2=0;
    
    storeInorder(root1, arr1, index1);
    storeInorder(root2, arr2, index2);
    
    cout<<"common nodes: ";
    printCommon(arr1, index1, arr2, index2);
    cout<<endl;
    
    delete[] arr1;
    delete[] arr2;
}

void printCommon(int arr1[], int n1, int arr2[], int n2){
    int i=0, j=0;
    
    while(i < n1 && j < n2){
        if(arr1[i] == arr2[j]){
            cout<<arr1[i]<<" ";
            i++;
            j++;
            
        }else if(arr1[i] < arr2[j]){
            i++;
            
        }else{
            j++;
        }
    }
}

void storeInorder(Node* root, int arr[], int &idx){
    if(!root) return;
    
    storeInorder(root->left, arr, idx);
    arr[idx++]=root->data;
    storeInorder(root->right, arr, idx);
}


