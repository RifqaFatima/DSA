// Q) write in a text file the list of edges and vertices V:{a,b,c,d,e} E:{(a,b),(a,d),(b,b),(b,e),(c,a),(c,c),(c,d),(d,d),(d,e),(e,a),(e,e)}
// read them onto the console
//build a graph out of them try list representation
// if the graph is undirected, make it directed and vice versa

#include <iostream>
#include<fstream>
using namespace std;

class Node{
    public:
    char c;
    Node* next;
    
    Node(char ch){
        c = ch;
        next = nullptr;
    }
};

class Graph{
    public:
    int numVertices;
    Node**adjList; //ptr to array of nodeptrs
    Graph(int n){
        numVertices = n;
        adjList = new Node*[n];
        
        for(int i=0;i<n;i++){
            adjList[i] = nullptr;
        }
    }
    
    void addEdge(char src, char dest){
        Node* newNode=new Node(dest);
        newNode->next = adjList[src-'a'];
        adjList[src-'a'] = newNode;
    }
    
    void print(){
        for(int i=0; i<numVertices; i++){
            cout<<char(i+'a')<<": ";
            Node* temp = adjList[i];
            while(temp){
                cout<<temp->c<<"->";
                temp = temp->next;
            }
            cout<<"NULL\n";
            
        }
    }
    
    bool isUndirected(){
        for(int i=0; i<numVertices; i++){
            Node* temp = adjList[i];
            while(temp){
                char u = temp->c;
                Node* check = adjList[u-'a'];
                bool found = false;
                while(check){
                    if(check->c == i+'a'){
                        found = true;
                        break;
                    }
                    check = check->next;
                    
                }
                if(!found) return false;
                temp = temp->next;
            }
            
        }
        return true;
        
    }
    
    void convertUndirected(){
        for(int i=0; i<numVertices; i++){
            Node* temp = adjList[i];
            while(temp){
                int destIdx = temp->c-'a';
                Node* check =  adjList[destIdx];
                bool exists = false;
                while(check){
                    if(check->c == i+'a'){
                        exists = true;
                        break;
                    }
                    check = check->next;
                }
                if(!exists){
                    addEdge(temp->c, char('a'+i));
                    
                }
                temp = temp->next;
            }
        }
    }
    
    void toDirected(){
        for(int i=0; i<numVertices; i++){
            Node* temp = adjList[i];
            while(temp){
                int u = temp->c - 'a'; 
                Node* check = adjList[u];
                Node* prev = nullptr;
                while(check){
                    if(check->c == char('a'+i)){
                        //delete
                        if(prev){
                            prev->next = check->next;
                        }else{
                            adjList[u] = check->next;
                        }
                        delete check;
                        break;
                    }
                    prev = check;
                    check = check->next;
                }
                temp = temp->next;
            }
            
           
        }
        
    }
    
    
};


int main(){
    ofstream outfile("input.txt");
    outfile<<"V: {a, b, c, d ,e}\n";
    outfile<<"E: {(a,b),(a,d),(b,b),(b,e),(c,a),(c,c),(c,d),(d,d),(d,e),(e,a),(e,e)}\n";
    outfile.close();
    
    ifstream infile("input.txt");
    string vL;
    string eL;
    getline(infile, vL);
    getline(infile, eL);
    cout<<vL<<endl;
    cout<<eL<<endl;
    
    int numV=0;
    for(int i=0; vL[i]!='\0'; i++){
        if(vL[i]>='a' && vL[i]<='z'){
            numV++;
        }
    }
    
    Graph g(numV);
    
    for(int i=0; i<eL.length(); i++){
        char ctr = eL[i];
        if(ctr=='(' && i+3<eL.length()){
            char u = eL[i+1];
            char v = eL[i+3];
            g.addEdge(u,v);

        }
    }
    g.print();
     if(g.isUndirected()) {
        cout << "\nGraph is Undirected. Converting to Directed...\n";
        g.toDirected();
    }else {
        cout << "\nGraph is Directed. Converting to Undirected...\n";
        g.convertUndirected();
    }
    
    g.print();
    
    
    
}
