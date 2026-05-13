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


class queue {
public:
    int* arr;
    int front, rear, size;

    queue(int s) {
        size = s;
        arr = new int[size];
        front = -1;
        rear = -1;
    }

    void push(int x) {
        if (rear == size - 1) {
            cout << "Queue overflow\n";
            return;
        }
        if (front == -1)
            front = 0;
        arr[++rear] = x;
    }

    void pop() {
        if (front == -1 || front > rear) {
            cout << "Queue underflow\n";
            return;
        }
        front++;
    }

    int frontEle() {
        if (front == -1 || front > rear) {
            cout << "Queue empty\n";
            return -1;
        }
        return arr[front];
    }

    bool empty() {
        return front == -1 || front > rear;
    }

    ~queue() {
        delete[] arr;
    }
};

void printPath(int parent[], int src, int target){
    if(target == -1) return;
    if(target == src){
        cout<<src<<" ";
        return;
    }
    printPath(parent, src, parent[target]);
    cout<<target<<" ";

}
void bfs(Graph& g, int target){
    int v = g.numVertices;

    int* dist = new int[v];
    int* visited = new int[v];
    int* parent = new int[v];
    for(int i=0; i<v; i++){
        dist[i] = -1;
        parent[i] = -1;
        visited[i] = 0;
    }
    queue q(v);

    for(int i=0; i<v; i++){
        if(!visited[i]){
            q.push(i);
            visited[i] = 1;
            dist[i] = 0;

            while(!q.empty()){
                int node = q.frontEle();
                q.pop();

                Node* temp = g.adjLists[node];
                while(temp!=nullptr){
                    int neib = temp->data;

                    if(visited[neib]==0){
                        dist[neib] = dist[node]+1;
                        visited[neib] = 1;
                        parent[neib] = node;
                        q.push(neib);
                    }
                    temp = temp->next;
                }
            } 
        }
    }

    if(dist[target] == -1){
        cout<<"no path exists\n";
    }else{
        cout<<"Shortest distance: " << dist[target] << "\n";
        cout << "Shortest path: ";
        printPath(parent, 0, target);
    }
    cout<<dist[target];
    delete[] dist;
    delete[] visited;


    
}