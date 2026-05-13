#include <iostream>
#include <vector>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class Graph {
public:
    int numVertices;
    Node** adjLists;

    Graph(int vertices) {
        numVertices = vertices;
        adjLists = new Node*[vertices];
        for (int i = 0; i < vertices; i++) {
            adjLists[i] = nullptr;
        }
    }

    void addEdge(int src, int dest);
    void printGraph();
   
};

void Graph::addEdge(int src, int dest) {
    Node* newNode = new Node(dest);
    newNode->next = adjLists[src];
    adjLists[src] = newNode;
}

void Graph::printGraph() {
    for (int i = 0; i < numVertices; i++) {
        cout << i << " : ";
        Node* t = adjLists[i];
        while (t) {
            cout << t->data << "->";
            t = t->next;
        }
        cout << "NULL\n";
    }
}

bool dfs(int node, Graph& g, int path[], int visited[]){

    visited[node] = 1;
    path[node] = 1;

    Node* temp = g.adjLists[node];

    while(temp!=nullptr){
        int neib = temp->data;
        if(path[neib] == 1 ) return 1;

        if (visited[neib]) continue; 

        if(dfs(neib, g, path, visited)) return 1;
        temp= temp->next;
    
    }
    path[node] =0;
    return 0;

}

bool isCycle(Graph& g, int src){
    int v = g.numVertices;

    int* path = new int[v];
    for(int i=0; i<v; i++){
        path[i] = 0;
    }

    int* visited = new int[v];
    for(int i=0; i<v; i++){
        visited[i] = 0;


    dfs(src, g, path, visited);

    delete[] visited;
    delete[] path;
}

int main() {
   
   
    int V, E;
    cin >> V >> E;

    Graph g(V);

    int u, v;
    for (int i = 0; i < E; i++) {
        cin >> u >> v;
        g.addEdge(u, v);   // directed
        // g.addEdge(v, u); // uncomment for undirected
    }

    int src;
    cin >> src;


}