#include <iostream>
using namespace std;

class stack{
    public:
    int* arr;
    int top, size;

    stack(int s){
        size=s;
        arr= new int[s];
        top = -1;
    }

    void push(int val){
        if(top == size-1){
            cout<<"overflow";
            return;
        }
        arr[++top] = val;
    }

    void pop(){
        if(top == -1){
            cout<<"underflow";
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

void printPath(int parent[], int src, int v){
    if(v == -1) return;

    if(v == src){
        cout << src << " ";
        return;
    }

    printPath(parent, src, parent[v]);
    cout << v << " ";
}


void dfs(int node, Graph& g, bool visited[], stack& st){
    visited[node] = 1;
    Node* temp = g.adjLists[node];
    while(temp!=nullptr){
        int neib = temp->data;
        if(!visited[neib]){
            dfs(neib, g, visited, st);
        }
        temp= temp->next;
    }
    st.push(node);
}

void topoSort(Graph& g, int target){
    int v = g.numVertices;

    bool* visited = new bool[v];
    stack st(v);
    int* dist = new int[v];
    int* parent = new int[v];



    for(int i=0; i<v; i++){
        visited[i] =0;
        dist[i]=INT_MAX;
        parent[i] = -1;
    }

    dfs(0, g, visited, st);

    dist[0] = 0;

    while(!st.empty()){
        int node = st.peek();
        st.pop();

        if(dist[node] != INT_MAX){
            Node* temp = g.adjLists[node];

            while(temp!=nullptr){
                int neib = temp->data;
                int wt = temp->weight;

                if(dist[neib] > dist[node] + wt){
                dist[neib] = dist[node] + wt;
                parent[neib] = node;   // ⭐ store path
                }

                temp = temp->next;
            }

        }
        

    }
    if(dist[target] == INT_MAX){
        cout << "No path exists\n";
    } else {
        cout << "Shortest distance = " << dist[target] << "\n";
        cout << "Path: ";
        printPath(parent, 0, target);
        cout << "\n";
    }

    delete[] visited;
    delete[] dist;
    delete[] parent;

}
