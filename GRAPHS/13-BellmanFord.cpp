#include <iostream>
#include<queue>
#include<functional>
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

void bellmanFord(Graph& g, int s, int dist[]){
    int n = g.numVertices;

    
    dist[s] = 0;

    //relax all edges n-1 times
    for(int i=0; i<n-1; i++){
        for(int i=0; i<n; i++){
            Node* temp = g.adjLists[i];
            while(temp){
                int neib = (*temp).data;
                int wt = (*temp).weight;
                if(dist[neib] > dist[i]+wt){
                    dist[neib] = dist[i] + wt;
                }
                temp = temp->next;
            }
        }
    }
    bool hasNegativeCycle=false;
    for(int i=0; i<n; i++){
        Node* temp = g.adjLists[i];
            while(temp){
                int neib = (*temp).data;
                int wt = (*temp).weight;
                if(dist[neib] > dist[i]+wt){
                   hasNegativeCycle=true;
                   break;
                }
                temp = temp->next;
            }

    }
    if(hasNegativeCycle){
    for(int i=0; i<n; i++)
        dist[i] = -1;
    }


}

int main(){
    int v, e,s;
    cin>>v>>e>>s;

    Graph g(v);

    int* dist = new int[v];
    for(int i=0; i<v; i++){
        dist[i] = INT_MAX;
    }

    bellmanFord(g, s, dist);
    cout << "Distances from source " << s << ":\n";
    for(int i = 0; i < v; i++) {
        if(dist[i] == -1){
            cout << i << ": Negative cycle detected\n";
            break;
        }
            
        else if (dist[i] == INT_MAX) {
            cout << i << ": INF\n";
        }
        
        else cout << i << ": " << dist[i] << endl;
    }

    delete[] dist;

}