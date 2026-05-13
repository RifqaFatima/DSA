#include<iostream>
#include<fstream>
#include<cstring>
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
int main(){

    ofstream outfile("input.txt");
    outfile<<"V1:{1, 2, 3, 4}\n";
    outfile<<"E1:{(0,1), (0,2), (1,3)}\n";
    outfile<<"V2: {a,b,c,d}\n";
    outfile<<"E2:{(a,b), (a,c), (b,d)}\n";
    outfile.close();

    ifstream infile("input.txt");
    string vertex1,edges1,vertex2,edges2;
    getline(infile, vertex1);
    getline(infile, edges1);
    getline(infile, vertex2);
    getline(infile, edges2);
    infile.close();

    int vertexCount1=0, vertexCount2=0;
    for(int i=0; i<vertex1.length(); i++){
        char char1= vertex1[i];
        if (char1 >= 'a' && char1 <= 'z') vertexCount1++;
    }

    for(int i=0; i<vertex2.length(); i++){
        char char2= vertex2[i];
        if (char2 >= 'a' && char2 <= 'z') vertexCount2++;
    }

    Graph g1(vertexCount1), g2(vertexCount2);

    for (int i = 0; i < edgeLine1.length(); i++) {
        if (edgeLine1[i] == '(' && i + 3 < edgeLine1.length()) {
            int u = edgeLine1[i + 1] - '0'; // directly subtract '0' to get int
            int v = edgeLine1[i + 3] - '0';
            g1.addEdge(u, v);
        }
    }

    for (int i = 0; i < edgeLine2.length(); i++) {
        if (edgeLine2[i] == '(' && i + 3 < edgeLine2.length()) {
            int u = edgeLine2[i + 1] - 'a'; // map 'a' to 0, 'b' to 1, etc.
            int v = edgeLine2[i + 3] - 'a';
            g2.addEdge(u, v);
        }
    }
    



}






//copepaste
#include <iostream>
#include <fstream>
#include <cstring>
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
    Node** adjList;

    Graph(int n) {
        numVertices = n;
        adjList = new Node*[n];
        for (int i = 0; i < n; i++) {
            adjList[i] = nullptr;
        }
    }

    void addEdge(int src, int dest) {
        Node* newNode = new Node(dest);
        newNode->next = adjList[src];
        adjList[src] = newNode;
    }

    void printGraph() {
        for (int i = 0; i < numVertices; i++) {
            cout << i << " : ";
            Node* temp = adjList[i];
            while (temp) {
                cout << temp->data << "->";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }

    void sortAdjacency() {
        for (int i = 0; i < numVertices; i++) {
            Node* sorted = nullptr;
            Node* curr = adjList[i];
            while (curr) {
                Node* next = curr->next;
                if (!sorted || curr->data < sorted->data) {
                    curr->next = sorted;
                    sorted = curr;
                } else {
                    Node* temp = sorted;
                    while (temp->next && temp->next->data < curr->data) {
                        temp = temp->next;
                    }
                    curr->next = temp->next;
                    temp->next = curr;
                }
                curr = next;
            }
            adjList[i] = sorted;
        }
    }

    bool compareGraphs(Graph& otherGraph) {
        for (int i = 0; i < numVertices; i++) {
            Node* temp1 = adjList[i];
            Node* temp2 = otherGraph.adjList[i];
            while (temp1 && temp2) {
                if (temp1->data != temp2->data) return false;
                temp1 = temp1->next;
                temp2 = temp2->next;
            }
            if ((temp1 && !temp2) || (!temp1 && temp2)) return false;
        }
        return true;
    }
};

int main() {
    ifstream infile("input.txt");
    string vertexLine1, edgeLine1, vertexLine2, edgeLine2;

    getline(infile, vertexLine1);
    getline(infile, edgeLine1);
    getline(infile, vertexLine2);
    getline(infile, edgeLine2);
    infile.close();

    int vertexCount1 = 0, vertexCount2 = 0;
    for (char ch : vertexLine1) if (ch >= 'a' && ch <= 'z') vertexCount1++;
    for (char ch : vertexLine2) if (ch >= 'a' && ch <= 'z') vertexCount2++;

    if (vertexCount1 != vertexCount2) {
        cout << "Graphs are not isomorphic (different vertex count).\n";
        return 0;
    }

    Graph g1(vertexCount1), g2(vertexCount1);

    for (int i = 0; i < edgeLine1.length(); i++) {
        if (edgeLine1[i] == '(' && i + 3 < edgeLine1.length()) {
            int u = edgeLine1[i + 1] - 'a';
            int v = edgeLine1[i + 3] - 'a';
            g1.addEdge(u, v);
        }
    }
    for (int i = 0; i < edgeLine2.length(); i++) {
        if (edgeLine2[i] == '(' && i + 3 < edgeLine2.length()) {
            int u = edgeLine2[i + 1] - 'a';
            int v = edgeLine2[i + 3] - 'a';
            g2.addEdge(u, v);
        }
    }

    g1.sortAdjacency();
    g2.sortAdjacency();

    cout << "Graph 1:\n"; g1.printGraph();
    cout << "Graph 2:\n"; g2.printGraph();

    if (g1.compareGraphs(g2)) cout << "The graphs are isomorphic.\n";
    else cout << "The graphs are not isomorphic.\n";

    return 0;
}
