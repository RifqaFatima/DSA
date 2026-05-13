#include<iostream>
#include<vector>
using namespace std;


int main(){
    int vertex, edges;
    cin>>vertex>>edges;

    vector<vector<bool>> AdjMat(vertex, vector<bool>(vertex, 0));
    // a vector of boolean vectors AdjMat
    //size of adjmat = vertex
    //initialise adj matrix with 0 how? since adj matrix ke elements are basically boolean vectors, 
    //you need to initialise boolean vectors each of size vertex 

    
    int u, v;
    for(int i=0 ; i<edges; i++){
        cin>>u>>v;
        AdjMat[u][v] = 1;
        AdjMat[v][u] = 1;
    }

    for(int i=0; i<vertex; i++){
        for(int j=0; j<vertex; j++){
            cout<<AdjMat[i][j]<<" ";
        }
        cout<<endl;
    }
    
    
    cout<<"hello";
    return 0;
}