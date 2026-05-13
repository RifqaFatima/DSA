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
void dfs(int src, Graph& g, bool visited[]){
    visited[src] = 1;
    cout<<src<<" ";

    Node* temp = g.adjLists[src];
    while(temp !=nullptr){
        int neigh = temp->data;
        if(!visited[neigh]){
            dfs(neigh, g, visited);
        }
        temp = temp->next;
    }


}
void DFSGraph(Graph& g, int src){
    bool* visited = new bool[g.numVertices];
    for (int i = 0; i < g.numVertices; i++)
        visited[i] = false;

    dfs(src, g, visited);

    delete[] visited;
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