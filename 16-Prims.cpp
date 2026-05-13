//for v vertices, MST always has v-1 edges.
//Prim’s algorithm builds the MST one vertex at a time, starting from any vertex 
//(you used 'A'), by greedily choosing the minimum-weight edge that connects a vertex inside the MST to a vertex outside the MST.
/* start with any vertex, mark it as included in mst
    among all edges from the included set to the rest, pick the min-weight edge
    include the destination vertex of that edge in the mst
    repeat until all vertices included*/

#include<iostream>
#include<fstream>
using namespace std;

class Node{
    public:
    char data;
    int weight;
    Node* next;
    
    Node(char c, int w){
        data = c;
        weight = w;
        next = nullptr;
    }
};

class Graph{
    public:
    int numVertices;
    Node**adjList;
    
    Graph(int n){
        numVertices = n;
        adjList = new Node*[n];
        
        for(int i=0; i<n; i++){
            adjList[i] = nullptr;
        }
    }
    
    void addEdge(char src, char dest, int weight){
        Node* newNode = new Node(dest, weight);
        newNode->next = adjList[src-'A'];
        adjList[src-'A'] = newNode;
        
        Node* newNode2 = new Node(src, weight); // because undirected
        newNode2->next = adjList[dest - 'A'];
        adjList[dest - 'A'] = newNode2;
    }
    
    void print(){
        for (int i = 0; i < numVertices; i++) {
            cout << (char)('A' + i) << ": ";
            Node* temp = adjList[i];
            while (temp) {
                cout << "(" << temp->data << ", " << temp->weight << ") -> ";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }
    
    void primMST(){
        int* key = new int[numVertices]; //min weight edge to vertex
        bool* inMST = new bool[numVertices]; //whether vertex is in in MST
        char* parent = new char[numVertices]; //store MST edges
        
        //initialise
        for(int i=0; i<numVertices; i++){
            key[i] = 100;
            inMST[i] = false;
            parent[i] = '-';
        }
        
        key[0] = 0; //start from vertex A
        
        for(int count=0; count<numVertices-1; count++){
            //find vertex not in MST with min key
            int minKey = 100, u = -1;
            
            for(int v =0; v<numVertices; v++){
                if(!inMST[v] && key[v]<minKey){
                    minKey = key[v];
                    u = v;
                }
            }
            
            inMST[u] = true;
            //traverse the adj list of u and update keys
            Node* temp = adjList[u];
            while(temp){
                int v = temp->data-'A';
                if(!inMST[v] && temp->weight < key[v]){
                    key[v] = temp->weight;
                    parent[v] = 'A' + u;
                }
                temp = temp->next;
            }
            
        }
         // Print the resulting MST
        for (int i = 1; i < numVertices; i++) {
            cout << parent[i] << " - " << (char)('A' + i)<< " with weight " << key[i] << endl;
        }
        delete[] key;
        delete[] inMST;
        delete[] parent;
    }
    
};
int main(){
    ofstream outfile("input.txt");
    outfile<<"V: {A,B,C,D,E}\n";
    outfile<<"E: {(A,C,5),(A,D,3),(A,E,2),(D,E,7),(D,C,4),(E,B,6),(C,E,8)}\n";
    outfile.close();
    
    ifstream infile("input.txt");
    string vL,eL;
    getline(infile, vL);
    getline(infile, eL);
    infile.close();
    
    int numV=0;
    for(int i=0; vL[i]!='\0'; i++){
        if(vL[i]>='A' && vL[i]<='Z'){
            numV++;
        }
    }
    
    Graph g(numV);
    
    for(int i=0; eL[i]!='\0'; i++){
        if(eL[i]=='('){
            char u = eL[i+1];
            char v = eL[i+3];
            int j = i+5;
            int weight = 0;
            
            while(eL[j]!=')'){
                weight = weight*10+(eL[j]-'0');
                j++;
            }
            
            g.addEdge(u,v,weight);
            i=j;
        }
    }
    cout << "\nGraph:\n";
    g.print();

    g.primMST();

    return 0;
    
    
}