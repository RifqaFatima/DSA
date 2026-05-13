#include <iostream>
#include<climits>
#include<queue>
#include<functional>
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

void printMST(Graph& g){
    int V = g.numVertices;

    
    int* inMST = new int[V];
    int* parent = new int[V];

    //PQ: wt, node, parent
    
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>> , greater<pair<int, pair<int, int>>>>pq;
    int cost=0;
    pq.push({0,{0,-1}});

    while(!pq.empty()){
        
        int wt = pq.top().first;
        int node = pq.top().second.first;
        int par = pq.top().second.second;

        pq.pop();

        if(!inMST[node]){
            inMST[node] = 1;
            cost +=wt;
            parent[node] = par;
        }

        Node* temp = g.adjLists[node];
        while(temp){
            int neib = temp->data;
            int wt = temp->weight;
            if(!inMST[neib]){
                pq.push({wt,{neib, node}});
                
                

            }
            temp = temp->next;
        }
    }


}