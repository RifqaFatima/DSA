#include <iostream>
#include<fstream>
using namespace std;

class Node{
    public:
    int data;
    Node* next;
    
    Node(int val){
        data = val;
        next = nullptr;
    }
    
};

class Graph{
    public:
    int numVertices;
    Node** adjLists;
    
    Graph(int n){
        numVertices = n;
        adjLists = new Node*[n];
        for(int i=0; i<n; i++){
            adjLists[i] = nullptr;
        }
    }
    
    void addEdge(int src, int dest){
        Node* newNode = new Node(dest);
        newNode->next = adjLists[src];
        adjLists[src] = newNode;
        
        Node* newNode2 = new Node(src);
        newNode2->next = adjLists[dest];
        adjLists[dest] = newNode2;
        
    }
    
    void printGraph(){
        for(int i=0; i<numVertices; i++){
            cout<<i<<" : ";
            Node* temp = adjLists[i];
            while(temp){
                cout<<temp->data<<"->";
                temp = temp->next;
            }
            cout<<"NULL\n";
        }
    }
    
    void DFSUtil(int v, bool visited[]){
        visited[v] = true;
        cout<<v<<" ";
        
        Node* temp = adjLists[v];
        while(temp!=nullptr){
            if(!visited[temp->data]){
                DFSUtil(temp->data, visited);
            }
            temp = temp->next;
        }
        
        
    }
    
    void DFS(int start){
        bool* visited = new bool[numVertices];
        for(int i=0; i<numVertices; i++) visited[i] = false;
        
        DFSUtil(start, visited);
        
        delete[] visited;
    }
    
};

int main()
{
    ofstream outfile("input.txt");
    outfile<<"V: {0,1,2,3,4}\n";
    outfile<<"E: {(0,2),(0,3),(0,4),(3,4),(3,2),(4,1),(2,4)}\n";
    outfile.close();
    
    ifstream infile("input.txt");
    string vertexLine;
    string edgeLine;
    getline(infile, vertexLine);
    getline(infile, edgeLine);
    infile.close();
    
    int numV = 0;
    for(int i = 0; i < vertexLine.length(); i++) {
        if (vertexLine[i] >= '0' && vertexLine[i] <= '9') {
            numV++;
        }
    }
    Graph g(numV);
    
    for(int i=0; i<edgeLine.length(); i++){
        if(edgeLine[i] == '('){
            int j = i+1;
            int src =0, dest = 0;
            
            //extract the first number;
            while(edgeLine[j]!=','){
                src = src*10 + (edgeLine[j]-'0');
                j++;
            }
            
            j++;
            
            while(edgeLine[j]!=')'){
                dest = dest*10 + (edgeLine[j]-'0');
                j++;
            }
            g.addEdge(src, dest);
            i = j;
        }
    }
    cout<<"\nGraph\n";
    g.printGraph();
    cout<<"DFS\n";
    g.DFS(0);

    
   

    return 0;
}