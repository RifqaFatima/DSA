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

    Node* newNode2 = new Node(src);
    newNode2 ->next = adjLists[dest];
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
void DFS(int i, Graph& g, int visited[]){
    visited[i] = true;
    Node* temp = g.adjLists[i];
    while(temp){
        int neib = (*temp).data;
        if(!visited[neib]){
            DFS(neib, g, visited);
        }
        temp = temp->next;
    }
    return;
}
int isEuler(Graph& g, int deg[]){
    //EC
    
    int n = g.numVertices;
    int* visited = new int[n];
    for(int i=0; i<n; i++){
        visited[i] = 0;
    }
    //calculate degree of each node
    for(int i=0; i<n; i++){
        Node* temp = g.adjLists[i];
        while(temp){
            int neib = (*temp).data;
            deg[neib] = deg[neib]+1;
            temp= temp->next;
        }
    }

    //all node should ahve even degree==EC return 1, for EP return 2
    int oddCount=0;
    for(int i=0; i<n; i++){
        if(deg[i]%2 != 0) ++oddCount;
    }
    if(oddCount!=2 && oddCount!=0){
        
        delete[] visited;
        return 0;
    }

    //all non zero nodes must eb connected
    int start = -1;
    for (int i = 0; i < n; i++) {
        if (deg[i] > 0) {
            start = i;
            break;
        }
    }

    if (start == -1) return 2; // no edges → Euler circuit

    DFS(start, g, visited);

    //if non zero si unvisited --> its nto part of component --> no ec
    for (int i = 0; i < n; i++) {
        if (deg[i] > 0 && !visited[i]) {
            delete[] deg;
            delete[] visited;
            return 0;
        }
    }

    delete[] deg;
    delete[] visited;

    if (oddCount == 0) return 2; // Euler Circuit
    return 1;                   // Euler Path

}

/* -------- REMOVE EDGE -------- */

void removeEdge(Graph& g, int u, int v) {
    Node** temp = &g.adjLists[u];
    while (*temp && (*temp)->data != v)
        temp = &((*temp)->next);

    if (*temp) {
        Node* del = *temp;
        *temp = del->next;
        delete del;
    }
}

/* -------- PRINT EULER PATH -------- */

void printEulerUtil(Graph& g, int u) {
    Node* temp = g.adjLists[u];
    while (temp) {
        int v = temp->data;

        removeEdge(g, u, v);
        removeEdge(g, v, u);

        printEulerUtil(g, v);

        temp = g.adjLists[u];
    }
    cout << u << " ";
}

void printEuler(Graph& g, int deg[]){
    int res = isEuler(g, deg);

    if(res == 0){
        cout << "No Euler Path or Circuit\n";
        return;
    }

    int start = 0;
    //if euler Path, start at odd degree
    if(res==1){
        for(int i=0; i<g.numVertices; i++){
            if(deg[i]%2 != 0){
                start = i;
                break;
            }
        }
    }

    if(res==2){
        cout << "Euler Circuit: ";
    }
    else{
        cout << "Euler Path: ";
    }   

    printEulerUtil(g, start);
    cout << endl;
}


int main(){
    
    int n = 5;
    Graph g(n);

    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 0);
    g.addEdge(0, 3);
    g.addEdge(3, 4);
    g.addEdge(4, 0);

    int* deg = new int[n];
    for (int i = 0; i < n; i++)
        deg[i] = 0;

    printEuler(g, deg);
}

