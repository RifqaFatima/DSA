#include <iostream>
#include <vector>
using namespace std;

class stack{
    public:
    int* arr;
    int top, size;

    stack(int s){
        size=s;
        arr = new int[s];
        top=-1;
    }

    void push(int x){
        if(top==size-1){
            cout << "Stack Overflow\n";
            return;
        }
        arr[++top] = x;
    }

    void pop(){
        if(top==-1){
            cout<< "Stack Underflow\n";
            return;
        }
        top--;
    }

    int peek(){
        if(top==-1){
            cout << "Stack is empty\n";
            return -1;
        }
        return arr[top];
    }

    bool empty(){
        return top==-1;
    }

    ~stack(){
        delete[] arr;
    
    }
   
};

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

void dfs(int node, Graph& g, stack& st, bool visited[]){
    visited[node] = 1;

    Node* temp = g.adjLists[node];
    while(temp!=nullptr){
        int neigh = temp->data;
        if(!visited[neigh]){
            dfs(neigh,g,st,visited);
        }
        temp = temp->next;
    }
    st.push(node);
}

void topological(Graph& g){
    bool* visited = new bool[g.numVertices];
    for(int i=0; i<g.numVertices; i++){
        visited[i]=0;
    }
    stack st(g.numVertices);
    for(int i=0; i<g.numVertices; i++){
        if(!visited[i]){
            dfs(i, g, st, visited);
        }
    }

    
    while (!st.empty()) {
        cout << st.peek() << " ";
        st.pop();
    }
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