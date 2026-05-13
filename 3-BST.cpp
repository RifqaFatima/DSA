--***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***---***
//BUILD FROM PREORDER ARRAY
//USING VECTORS:
Node* BstFromPre(vector<int>& pre, int &index, int lower, int upper){
    
    if(index==pre.size() || pre[index] < lower || pre[index] > upper){
        return NULL;
    }
    
    Node* root = new Node(pre[index++]);
    root->left = BstFromPre(pre, index, lower, root->data);
    root->right = BstFromPre(pre, index, root->data, upper);
    
    return root;
}


//NO VECTORS : ONLY DIFFERENCE IS IN MAIN, GIVE AN ARRAY AND DECLARE N AS NUMBER OF ELEMENTS IN ARRAY.
Node* BstFromPre(int pre[], int n, int &index, int lower, int upper){
    
    if(index==n || pre[index] < lower || pre[index] > upper){
        return NULL;
    }
    
    Node* root = new Node(pre[index++]);
    root->left = BstFromPre(pre, index, n, lower, root->data);
    root->right = BstFromPre(pre, index, n, root->data, upper);
    
    return root;
}
