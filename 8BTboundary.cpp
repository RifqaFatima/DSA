//without vectors
void leftBoundary(Node* root, char* arr, int &idx) {
    if (!root || (!root->left && !root->right)) return;
    arr[idx++] = root->data;
    if (root->left) leftBoundary(root->left, arr, idx);
    else leftBoundary(root->right, arr, idx);
}

// Leaf nodes
void leafNodes(Node* root, char* arr, int &idx) {
    if (!root) return;
    if (!root->left && !root->right) {
        arr[idx++] = root->data;
        return;
    }
    leafNodes(root->left, arr, idx);
    leafNodes(root->right, arr, idx);
}

// Right boundary (excluding leaves) — collected in reverse order
void rightBoundary(Node* root, char* arr, int &idx) {
    if (!root || (!root->left && !root->right)) return;
    if (root->right) rightBoundary(root->right, arr, idx);
    else rightBoundary(root->left, arr, idx);
    arr[idx++] = root->data; // store after recursive call to reverse
}

// Main boundary traversal
void boundaryTraversal(Node* root) {
    if (!root) return;

    char left[100], right[100], leaf[100];
    int l = 0, r = 0, f = 0;

    cout << root->data << " "; // Root always printed

    leftBoundary(root->left, left, l);
    leafNodes(root, leaf, f);
    rightBoundary(root->right, right, r);

    for (int i = 0; i < l; i++) cout << left[i] << " ";
    for (int i = 0; i < f; i++) cout << leaf[i] << " ";
    for (int i = r - 1; i >= 0; i--) cout << right[i] << " ";
}


//VECTORS
void leftSub(Node* root, vector<char>&ans){
    
    if(!root || (!root->left && !root->right)) return;
    
    ans.push_back(root->data);
    if(root->left){
        leftSub(root->left, ans);
    }else{
        leftSub(root->right, ans);
    }
    
}

void leaf(Node* root, vector<char>& ans){
    if(!root){
        return;
    }
    
    if(!root->right && !root->left){
        ans.push_back(root->data);
        return;
    }
    leaf(root->left, ans);
    leaf(root->right, ans);
}

void RightSub(Node* root, vector<char>& ans){
    
    if(!root || (!root->left && !root->right)) return;
    
    if(root->right){
        RightSub(root->right, ans);
    }else{
        RightSub(root->left, ans);
    }
    
    ans.push_back(root->data);
}

vector<char> boundary(Node* root){
    
    vector<char> ans;
    //root ko daalo
    ans.push_back(root->data);
    //left boundary element except leaf
    leftSub(root->left, ans);
    //leaf nodes
    if(root->right || root->right)
    leaf(root, ans);
    //Right boundary usko reverse order mein daal do except Leaf
    RightSub(root->right, ans);
    
    return ans;
}