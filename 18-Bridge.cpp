#include<iostream>
#include<vector>
using namespace std;

//undirected, unweighted graph.
class Node{
    public:
    int data;
    Node* next;

    Node(int val){
        data = val;
        next = nullptr;
    }

};

class Graph{
    public:
    int numVertices;
    Node** adjLists;

    Graph(int n){
        numVertices=n;
        adjLists= new Node*[n];

        for(int i=0; i<n; i++){
            adjLists[i] = nullptr;
        }
    }

    void addEdge(int dest, int src);
    void disp();
};

void Graph:: addEdge(int dest, int src){
    Node* newNode = new Node(dest);
    (*newNode).next = adjLists[src];
    adjLists[src] = newNode;

    Node* newNode2 = new Node(src);
    (*newNode2).next = adjLists[dest];
    adjLists[dest] = newNode2;
}

void Graph:: disp(){
    for(int i=0; i<numVertices; i++){
        cout<<i<<": ";
        Node* temp = adjLists[i];
        while(temp){
            cout<<temp->data<<"->";
            temp = temp->next;
        }
        cout<<"NULL\n";

    }
}

void DFS(int node, int par, Graph& g, int disc[], int low[], bool visited[], vector<vector<int>>& Bridges, int &count){
    visited[node]=1;
    disc[node]=low[node]=count;
    Node* temp = g.adjLists[node];
    while(temp){
        int neib = temp->data;
        //cond1: neib==parent
        if(neib == par){
            temp = temp->next;
            continue;
        }
        //cond2: neib already visited hai
        else if(visited[neib]){
            low[node]=min(low[node], disc[neib]);
        }
        //cond3: neib not viisted yet
        else{
            count++;
            DFS(neib, node, g, disc, low, visited, Bridges, count);
            //Bridge exists or not
           
            if(low[neib] > disc[node]){
                vector<int>temp;
                temp.push_back(node);
                temp.push_back(neib);
                Bridges.push_back(temp);

            }
             low[node] = min(low[node], low[neib]);
        }
        temp = temp->next;
    }


}

vector<vector<int>> bridges(Graph& g){

    int n = g.numVertices;

    vector<vector<int>>Bridges;
    int* disc = new int[n];
    int* low = new int[n];
    bool* visited = new bool[n];

    for(int i=0; i<n; i++){
        disc[i] = 0;
        visited[i]=0;
        low[i]=0;
    }

    int count=0;

    DFS(0, -1, g, disc, low, visited, Bridges, count);
    return Bridges;

}

int main(){

    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v) one per line:\n";
    for(int i = 0; i < E; i++){
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    cout << "\nAdjacency List:\n";
    g.disp();

    vector<vector<int>> ans = bridges(g);

    cout << "\nBridges in the graph:\n";
    if(ans.size() == 0){
        cout << "No bridges found\n";
    }
    else{
        for(int i = 0; i < ans.size(); i++){
            cout << ans[i][0] << " -- " << ans[i][1] << endl;
        }
    }

    return 0;
}
