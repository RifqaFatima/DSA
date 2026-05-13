#include<iostream>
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
    Graph doubleHopGraph();  // changed to return Graph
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

Graph Graph::doubleHopGraph() {
    Graph newGraph(numVertices);

    for (int u = 0; u < numVertices; u++) {
        bool* isDirectNeighbour = new bool[numVertices](); // initialize to false

        Node* temp = adjLists[u];
        while (temp) {
            isDirectNeighbour[temp->data] = true;
            temp = temp->next;
        }

        temp = adjLists[u];
        while (temp) {
            int v = temp->data;
            Node* w = adjLists[v];
            while (w) {
                int wVal = w->data;

                if (!isDirectNeighbour[wVal] && wVal != u) {
                    // check if edge already exists
                    Node* check = newGraph.adjLists[u];
                    bool exists = false;
                    while (check) {
                        if (check->data == wVal) {
                            exists = true;
                            break;
                        }
                        check = check->next;
                    }
                    if (!exists) {
                        newGraph.addEdge(u, wVal);
                        //newGraph.addEdge(wval, u); for undirected
                    }
                }
                w = w->next;
            }
            temp = temp->next;
        }

        delete[] isDirectNeighbour;
    }

    return newGraph;
}

int main() {
    int vertex, edges;
    cin >> vertex >> edges;

    Graph g(vertex);

    cout << "Edges?: \n";
    for (int i = 0; i < edges; i++) {
        int src, dest;
        cin >> src >> dest;
        g.addEdge(src, dest);
    }

    cout << "\nOriginal Graph:\n";
    g.printGraph();

    Graph doubleHop = g.doubleHopGraph();
    cout << "\nDouble Hop Graph:\n";
    doubleHop.printGraph();

    return 0;
}
