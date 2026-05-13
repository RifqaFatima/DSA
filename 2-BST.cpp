//MINIMUM DIFFERENCE BW VALUES OF ANY TWO NODES 
void minDiff(Node* root, int &prev, int &ans, bool &isFirst){
    if(!root) return;
    
    minDiff(root->left, prev, ans, isFirst);
    
    if(isFirst){
        isFirst = false;
    } else {
        ans = min(ans, root->data - prev);
    }
    
    prev = root->data;
    
    minDiff(root->right, prev, ans, isFirst);
}

int minDiffBwBSTNodeVals(Node* root){
    int prev = -1;
    int ans = INT_MAX;
    bool isFirst = true; // track the first element
    minDiff(root, prev, ans, isFirst);
    return ans;
}

---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***

//SUM OF K SMALLEST ELEMENTS
void Ksum(Node* root, int &sum, int &k){
    if(!root) return;
    
    Ksum(root->left, sum,k);
    k--;
    if(k>=0){
        sum+= root->data;
    }
    if(k<=0){
        return;
    }
    
    Ksum(root->right,sum,k);
    
}
int sumKSmallestNodes(Node* root, int k){
    int sum = 0;
    Ksum(root, sum, k);
    return sum;
}

---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***
//KTH LARGEST ELEMENT
//TRAVERSE RNL.
void find(Node* root, int &ele, int &k){
    if(!root) return;
    
    find(root->right, ele, k);
    k--;
    if(k==0){
        ele = root->data;
        return;
    }else{
        find(root->left, ele, k);
    }
    
}
int kthLargestEle(Node* root, int k){
    int ele = 0;
    find(root, ele, k);
    return ele;
}

---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***
//SORTED ARRAY TO BALANCED BST
Node* balancedBst(int arr[], int start, int end){
    if(start > end) return nullptr;
    
    int mid = (start+end)/2;
    Node* root = new Node(arr[mid]);
    
    root->left = balancedBst(arr, start, mid-1);
    root->right = balancedBst(arr, mid+1, end);
    
    return root;
    
}
