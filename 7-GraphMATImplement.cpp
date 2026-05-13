
#include<iostream>
using namespace std;

class graph{
    public: 
    int vertices;
    int **adjmatrix; //a pointer to an array of int pointers

    graph(int v){
        vertices = v;
        adjmatrix = new int*[v]; // create a dynamically allocated array of int pointers

        for(int i=0; i<v; i++){
            adjmatrix[i] = new int [v]; //each int ptr in the array will point to a dynamically created array of size v
            for(int j=0; j<v; j++){
                adjmatrix[i][j] = 0;
            }
        }
    }

    void Edge(int u, int v);
    void disp();
    void transpose();

};

void graph:: Edge(int u, int v){
    adjmatrix[u][v] = 1;
    
}

void graph:: disp(){
    for(int i=0; i<vertices; i++){
        for(int j=0; j<vertices; j++){
            cout<<adjmatrix[i][j]<<" ";
        }
        cout<<"\n";
    }

}

void graph:: transpose(){
    int **transposed = new int*[vertices];
    for(int i=0; i<numVertices; i++){
        transposed[i] = new int[vertices]; //each int ptr will point to a dynamically allocated array 
        for(int j=0; j<numVertices; j++){
            transposed[i][j] = adjmatrix[j][i];
        }
    }

    // Optional: replace original matrix with transposed one
    for(int i = 0; i < vertices; i++) {
        for(int j = 0; j < vertices; j++) {
            adjmatrix[i][j] = transposed[i][j];
        }
    }

    // Free memory of temp transpose if you don't need it anymore (or if you used it temporarily)
    for(int i = 0; i < vertices; i++) {
        delete[] transposed[i];
    }
    delete[] transposed;
}


//ADJ LIST----------------***-----------------------------***-------------------------------
class Node{
    public:
    int data;
    Node* next; //a pointer next that points to a node
    Node(int val){
        data = val;
        next = nullptr;
      
    }
};

class Graph{
    public:
    int numVertices;
    Node** adjLists; //a pointer to an array of Node* pointers. each pointer points to head of a linked list. we need this because we need to have an array of LL for an adjList

    Graph(int vertices){
        numVertices = vertices;
        adjLists = new Node*[vertices]; // an array taht consists of pointers to nodes. how many pointers to nodes? vertices
        // creates a dynamically allocated array of pointers 
        for(int i=0; i<vertices; i++){
            adjLists[i] = nullptr;
            //sets each pointer in the array to null
        }
    }

    void addEdge(int src, int dest);
    void printGraph();
    void getTranspose();
};

void Graph:: addEdge(int src, int dest){
    Node* newNode = new Node(dest); //create a node pointer that points to a newly created dest node
    newNode->next = adjLists[src];
    adjLists[src] = newNode;
}

void Graph:: printGraph(){
    for(int i=0; i<numVertices; i++){
        cout<<i<<" : ";
        Node* t = adjLists[i];
        while(t){
            cout<<t->data<<"->";
            t = t->next;
        }
        cout<<"NULL\n";
    }
}

void Graph:: getTranspose(){
    Graph transposed(numVertices);
    for(int i=0; i<numVertices; i++){
        Node* temp = adjLists[i]; //first node pointer, pehli LL accessed
        while(temp){
            int neighbour = temp->data; // temp ek pointer hai jisko equat krdiya first node ptr se. ab temp-> resolves the pointer and accesses the first value of LL1
            transposed.addEdge(neighbour, i);
            temp = temp->next;
        }
    }
    return transposed;
}

int main(){
    int vertex, edges;
    cin>>vertex>>edges;

    graph g1(vertex);
    Graph g(vertex);
    cout<<"edges: "<<endl;
    for(int i=0; i<edges; i++){
        int u, v;
        cin>>u>>v;
        g1.Edge(u,v);
        g.addEdge(src, dest);

    }
    g1.disp();
    g.printGraph();

    return 0;


}