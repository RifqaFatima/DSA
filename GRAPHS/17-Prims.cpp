#include <iostream>
#include<climits>
#include <vector>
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

    void addEdge(int src, int dest, int weight);
    void printGraph();
   
};

void Graph::addEdge(int src, int dest, int weight) {
    Node* newNode = new Node(dest, weight);
    newNode->next = adjLists[src];
    adjLists[src] = newNode;

    Node* newNode2 = new Node(src, weight);
    newNode2->next = adjLists[dest];
    adjLists[dest] = newNode2;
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

void primMST(Graph& g){
    int v = g.numVertices;
    int* edgeWt = new int[v]; //min weight edge to vertex
    bool* inMST = new bool[v]; //whether vertex is in in MST
    char* parent = new char[v]; //store MST edges
        
    //initialise
    for(int i=0; i<v; i++){
        edgeWt[i] = INT_MAX;
        inMST[i] = false;
        parent[i] = -1;
    }
        
    edgeWt[0] = 0; //start from vertex 0

    //find vertex not in MST that has min key
    for(int count=0; count<v-1; count++){
        //step1: pick minimum key vertex not in MST
        int minDist = INT_MAX;
        int u = -1;
        
        for(int V=0; V<v; V++){
            if(!inMST[v] && edgeWt[v]){
                minDist = edgeWt[v];
                u = v;
            }
           
        }
        inMST[u] = true;

        //STEP2: UPDATE KEYS OF ADJACENT VERTICES
        Node* temp = g.adjLists[u];
        while(temp){
            int neib = temp->data;
            int wt = temp->weight;

            if(!inMST[neib] && wt< edgeWt[neib]){
                edgeWt[neib] = wt;
                parent[neib] = u;
            }
            temp = temp->next;
        }
    }

     cout << "Edge \tWeight\n";
    for (int i = 1; i < v; i++) {
        cout << parent[i] << " - " << i << "\t" << edgeWt[i] << endl;
    }
}