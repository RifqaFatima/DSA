
//while doing dfs, if you reach a neighbour that is already visited and is not the parent/not the previous node, there is a cycle.
#include <iostream>
#include<fstream>
#include<cstring>
using namespace std;

class Node{
    public:
    char data;
    int weight;
    Node* next;
    Node(char val, int w){
        data = val;
        weight = w;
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
    
    int getIndex(char c){
        return c-'A';
    }
    void addEdge(char src, char dest, int weight){
        int srcIdx = getIndex(src);
        int destIdx = getIndex(dest);
        
        Node* newNode = new Node(dest, weight);
        newNode->next = adjLists[srcIdx];
        adjLists[srcIdx] = newNode;
        
        Node* newNode2 = new Node(src, weight);
        newNode2->next = adjLists[destIdx];
        adjLists[destIdx] = newNode2;
    }
    
    void printGraph(){
        for(int i=0; i<numVertices-1; i++){
            cout<<(char)('A'+i)<<": ";
            Node* temp = adjLists[i];
            while(temp){
                cout<<"("<<temp->data<<" , "<<temp->weight<<")->";
                temp= temp->next;
            }
            cout<<"NULL\n";
        }
    }
    /*void DFS(int v, bool visited[]){
        visited[v] = true;
        cout<<(char)(v+'A')<<" ";
        
        Node* temp = adjLists[v];
        while(temp!=nullptr){
            int tempIdx = getIndex(temp->data);
            if(!visited[tempIdx]){
                DFS(tempIdx, visited);
            }
            temp=temp->next;
        }
    
        
    }
    
    void dfs(char start){
        bool* visited = new bool[numVertices];
        for(int i=0; i<numVertices; i++){
            visited[i] = false;
        }
        int startIdx = getIndex(start);
        DFS(startIdx, visited);
        
        delete[] visited;
    }*/
    
    bool detectCycle(){
        bool* visited = new bool[numVertices];
        for(int i=0; i<numVertices; i++){
            visited[i] = false;
        }
        
        for(int u=0; u<numVertices; u++){
            if(!visited[u]){
                if(dfs(u,visited,-1)){
                    delete[] visited;
                    return true;
                }
            }
        }
        
        delete [] visited;
        return false;
    }
    
    bool dfs(int v, bool visited[], int parent){
        visited[v] = true;
        Node* temp = adjLists[v];
        while(temp!=nullptr){
            int tempIdx = getIndex(temp->data);
            if(!visited[tempIdx]){
                if(dfs(tempIdx, visited, v)){
                    return true;
                }
            }else if(tempIdx!=parent){
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
};

int main()
{
    ofstream outfile("input.txt");
    outfile<<"V: {A,B,C,D,E}\n";
    outfile<< "E: {(A,B,5),(B,E,7),(B,C,4),(C,D,6),(D,E,8)}\n";
    outfile.close();
    
    ifstream infile("input.txt");
    string vertexLine;
    string edgeLine;
    getline(infile, vertexLine);
    getline(infile, edgeLine);
    infile.close();
    
    //count vertices;
    int numV = 0;
    for(int i=0; i<vertexLine.length(); i++){
        if(vertexLine[i] >='A' && vertexLine[i] <='Z'){
            numV++;
        }
    }
    Graph g(numV);
    
    //parse edges
    for(int i=0;i<edgeLine.length(); i++){
        if(edgeLine[i]=='('){
            char src = edgeLine[i+1];
            char dest = edgeLine[i+3];
            int j= i+5;
            int weight = 0;
            
            while(edgeLine[j]!=')'){
                weight = weight*10 + (edgeLine[j] - '0');
                j++;
            }
            
            g.addEdge(src, dest, weight);
            i = j;
        }
    }
    
    cout << "\nGraph\n";
    g.printGraph();
    cout<<"Check for cycle in undirected graph\n";
    if(g.detectCycle()){
        cout<<"while doinbg dfs run, we reached a neighhbour that is already visited and is not the parent. Thus graph ahs cycle.\n";
    }else{
        cout<<"No cycle detected";
    }

    return 0;
}
