#include <iostream>
#include<fstream>
using namespace std;

class Node{
    public:
    char c;
    int weight;
    Node* next;
    Node(char ch, int w){
        c = ch;
        weight = w;
        next = nullptr;
    }
};

class Edge{
    public:
    char src, dest;
    int weight;
};

class Graph{
    public:
    int numVertices;
    Node** adjList; //ptr to Node* val/arr of Node*.
    
    Graph(int numV){
        numVertices = numV;
        adjList = new Node*[numV];
        
        for(int i=0; i<numV; i++){
            adjList[i] = nullptr;
        }
    }
    
    void addEdge(char src, char dest, int weight){
        Node* newNode = new Node(dest, weight);
        newNode->next = adjList[src-'A'];
        adjList[src-'A'] = newNode;
        
        Node* newNode2 = new Node(src, weight);
        newNode2->next = adjList[dest-'A'];
        adjList[dest-'A'] = newNode2;
        
    }
    
    void printGraph(){
        for(int i=0; i<numVertices; i++){
            cout<<(char)('A'+i)<<": ";
            Node* temp = adjList[i];
            while(temp){
                cout<<"("<<temp->c<<" , "<<temp->weight<<")->";
                temp = temp->next;
            }
            cout<<"NULL\n";
        }
    }
    
    //step1: function to collect all unique edges
void getAllEdges(Edge edges[], int&edgeCount){
    
    bool added[26][26] = {false};   //to avoid duplicate edges
    edgeCount = 0;
    
    for(int i=0; i<numVertices; i++){
        Node* temp = adjList[i];
        while(temp){
            char u = char('A' + i); //source Node
            char v = temp->c;
            
            if(!added[u-'A'][v-'A'] && !added[v-'A'][u-'A']){
                edges[edgeCount].src = u;
                edges[edgeCount].dest = v;
                edges[edgeCount].weight = temp->weight;
                edgeCount++;
                
                added[u-'A'][v-'A']=true;
                added[v-'A'][u-'A']=true;
            }
            temp = temp->next;
        }
        
    }
}
    
};

//sort edges by weight(BUBBLE SORT)==> n-1 iterations--> adj element se compare --> largest ko last mein push
void bubbleSort(Edge edges[], int n){
    for(int i=0; i<n-1; i++){
        for(int j=0; j<n-i-1; j++){
            if(edges[j].weight > edges[j+1].weight){
                Edge e = edges[j];
                edges[j] = edges[j+1];
                edges[j+1] = e;
            }
        }
        
    }
}

int findParent(int parent[], int i){
    if(parent[i] == i){
        return i;
    }else{
        return findParent(parent, parent[i]);
    }
}

void unionSets(int parent[], int x, int y){
    int xroot = findParent(parent, x);
    int yroot = findParent(parent, y);
    
    parent[xroot] = yroot;
}

void kruskalMST(Graph &g){
    
    int edgeCount = 0;
    Edge edges[100];
    g.getAllEdges(edges, edgeCount);
    
    bubbleSort(edges, edgeCount);
    
    int parent[26];
    
    
    //make each vertex its own parent
    for(int i=0; i<26; i++){
        parent[i] = i;
        
    }
    
    cout<<"\nEdges in MST: \n";
    int mstWeight = 0;
    for(int i=0; i<edgeCount; i++){
        int u = edges[i].src - 'A';
        int v = edges[i].dest - 'A';
        
        int setU = findParent(parent, u);
        int setV = findParent(parent, v);
        
        if(setU != setV){
            cout<<edges[i].src<<" - "<<edges[i].dest<<" : "<<edges[i].weight<<" \n";
            mstWeight+=edges[i].weight;
            unionSets(parent, setU, setV);
            
        }
    }
    cout<<"Total weight of MST: "<<mstWeight<<"\n";
    

}



int main()
{
    ofstream outfile("input.txt");
    outfile << "V: {A,B,C,D,E}\n";
    outfile << "E: {(A,C,5),(A,D,3),(A,E,2),(D,E,7),(D,C,4),(E,B,6),(C,E,8)}\n";
    outfile.close();

    ifstream infile("input.txt");
    string vL;
    string eL;
    getline(infile, vL);
    getline(infile, eL);
    infile.close();

    // Count vertices
    int numV = 0;
    for (int i = 0; i < vL.length(); i++) {
        if (vL[i] >= 'A' && vL[i] <= 'Z') {
            numV++;
        }
    }

    Graph g(numV);
    
    for(int i=0; i<eL.length(); i++){
        if(eL[i] == '('){
            char u = eL[i+1];
            char v = eL[i+3];
            int j= i+5;
            int w = 0;
            
            while(eL[j]!=')'){
                w = w*10 + (eL[j]-'0');
                j++;
                
            }
            g.addEdge(u,v,w);
            i=j;
        }
        
    }
    
    cout << "\nGraph\n";
    g.printGraph();
    
    kruskalMST(g);

    

    return 0;
}