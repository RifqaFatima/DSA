#include <iostream>
#include<climits>
using namespace std;

class Node {
public:
    int data;
    int weight;
    Node* next;
    Node(int val, int wt) {
        data = val;
        weight = wt;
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

    void addEdge(int src, int dest, int wt);
    void printGraph();
   
};

void Graph::addEdge(int src, int dest, int wt) {
    Node* newNode = new Node(dest, wt);
    newNode->next = adjLists[src];
    adjLists[src] = newNode;
}

void Graph::printGraph() {
    for (int i = 0; i < numVertices; i++) {
        cout << i << " : ";
        Node* t = adjLists[i];
        while (t) {
            cout << "("<<t->data <<", w="<<t->weight<< ") ->";
            t = t->next;
        }
        cout << "NULL\n";
    }
}

void printPathRec(int parent[], int s, int d){
    if(d == -1){
        return;
    }
    if(d == s){
        cout<<s<<" ";
        return;
    }
    printPathRec(parent, s, parent[d]);
    cout<<d<<" ";
}

void dijkstra(Graph& g, int s, int dest){
    int n = g.numVertices;

    bool* explored = new bool[n];
    int* dist = new int[n];
    int* parent = new int[n];

    for(int i=0; i<n; i++){
        explored[i] = 0;
        dist[i] = INT_MAX;
        parent[i] = -1;
    }
    dist[s] = 0;

    for(int i=0; i<n-1; i++){
        int u=-1;
        int minDist = INT_MAX;
        //find unexplored vertex with min dist ;
        for(int v=0; v<n; v++){
            if(!explored[v] && dist[v] < minDist){
                u=v;
                minDist  = dist[v];
            }
        }
        if(u == -1) break;
        explored[u] = true;

        //relax the adjacent vedges for the selected vertex
        Node* temp = g.adjLists[u];
        while(temp!=nullptr){
            int neib = temp->data;
            if(!explored[neib] && dist[neib] > dist[u]+(*temp).weight && dist[u]!=INT_MAX){
                dist[neib] = dist[u]+(*temp).weight;
                parent[neib] = u;
            }
            temp = (*temp).next;
        }
    
    }

    //print the shortest distances
       if (dist[dest] == INT_MAX) {
            cout << "No path exists\n";
        } else {
            cout << "Shortest distance = " << dist[dest] << endl;
            cout << "Path: ";
            printPathRec(parent, s, dest);
            cout << endl;
        }

        delete[] dist;
        delete[] explored;
        delete[] parent
        

}