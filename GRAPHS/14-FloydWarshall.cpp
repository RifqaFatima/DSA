#include<iostream>
#include<climits>
using namespace std;

class Graph{
    public:
    int numVertices;
    int** adjMatrix;

    Graph(int v){
        numVertices = v;
        adjMatrix = new int*[v];//arr of int* ptrs

        for(int i=0; i<v; i++){
            adjMatrix[i] = new int[v];
            for(int j=0; j<v; j++){
                adjMatrix[i][j] = -1;
            }

        }
    }
    void Edge(int u, int v, int wt);
    void disp();

};

void Graph::Edge(int u, int v, int wt){
    adjMatrix[u][v] = wt;
}

void Graph:: disp(){
    for(int i=0; i<numVertices; i++){
        for(int j=0; j<numVertices; j++){
            cout<<adjMatrix[i][j]<<" ";
        }
        cout<<"\n";
    }
}

void floyd(Graph& g){
    int n = g.numVertices;

    //replace -1 with INT_MAX nad diagonals with 0
    for(int i=0; i<n; i++)
    for(int j=0; j<n; j++)
    if(g.adjMatrix[i][j] == -1){
        g.adjMatrix[i][j] = INT_MAX;
    }
    else if(i==j){
        g.adjMatrix[i][j] =0;
    }
    //FLOYD WARSHALL
    for(int k=0; k<n; k++)
    for(int i=0; i<n; i++)
    for(int j=0; j<n; j++)
    {
        if(g.adjMatrix[i][k] == INT_MAX || g.adjMatrix[k][j] ==INT_MAX) continue;//avoid overdlow
        g.adjMatrix[i][j] = min(g.adjMatrix[i][j], g.adjMatrix[i][k] + g.adjMatrix[k][j]);
    }

    //print final answer
    for(int i=0; i<n; i++)
    for(int j=0; j<n; j++)
    {
        if(g.adjMatrix[i][j] == INT_MAX){
            g.adjMatrix[i][j] = -1;
        }

        cout<<g.adjMatrix[i][j];
    }



}

int main() {
    int v, e;
    cin >> v >> e;

    Graph g(v);

    int u, vtx, wt;
    for (int i = 0; i < e; i++) {
        cin >> u >> vtx >> wt;
        g.Edge(u, vtx, wt);   // directed weighted edge
    }

    cout << "All-pairs shortest paths:\n";
    floyd(g);

    return 0;
}