//using vectors
void Find(Node* root, int pos, int&l){
    if(!root) return;
    
    l = max(l,pos);
    
    Find(root->left, pos+1, l);
    Find(root->right, pos, l);
}
vector<int> diagonal(Node* root){
    int l = 0;
    Find(root, 0, l);
    
    vector<vector<int>> ans(l+1);
    findDig(root, 0, ans);
    
    vector<int> temp;
    for(int i=0; i<ans.size(); i++){
        for(intj=0; j<ans.size(); j++){
            temp.push_back(ans[i][j]);
        }
    }
    return temp;
}

void findDig(Node* root, int pos, vector<vector<int>>&ans){
    if(!root) return;
    ans[pos].push_back(root->data);
    findDig(root->left, pos+1, ans);
    findDig(root->right, pos, ans);
}

//using 2D arrays assuming max number of diagonal levels = 100 && max nodes per diagonal = 100
void Find(Node* root, int pos, int&left){
    if(!root) return;
    
    left = max(pos, left);
    Find(root->left, pos+1, left);
    Find(root->right, pos, left);
    
}

void findDig(Node* root, int pos, char ans[100][100], int count[100]){
    if(!root) return;
    ans[pos][count[pos]++] = root->data;
    findDig(root->left, pos+1, ans, count);
    findDig(root->right, pos, ans, count);
    
}

void diagonalView(Node* root){
    int l= 0;
    Find(root, 0, l);
    
    char ans[100][100];// ans[i] stores the elements of diagonal i (ie, value of l=i)
    int count[100]={0}; //count i is number of elements in diagonal i
    
    findDig(root, 0, ans, count);
    
    for(int i=0; i<=l; i++){
        for(int j=0; j<count[i]; j++){
            cout<<ans[i][j]<<" ";
        }
        cout<<endl;
    }
}