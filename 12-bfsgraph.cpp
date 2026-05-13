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

class Queue{
    public:
    int* arr; //a ptr pointing to int values
    int front, rear,size, capacity;
    Queue(int capacity){
        arr = new int[capacity];
        front = 0;
        rear = 0;
        size = 0;
        
    }
    
    void enqueue(int val){
        arr[rear++]=val;
        size++;
    }
    
    int dequeue(){
        size--;
        return arr[front++];
    }
    
    bool isEmpty(){
        return size==0;
        
    }
};
class Graph{
    public:
    int numVertices;
    Node**adjLists;
    
    Graph(int n){
        numVertices = n;
        adjLists = new Node*[n];
        for(int i=0; i<n; i++){
            adjLists[i]=nullptr;
        }
    }
    
    void addEdge(int src, int dest){
        Node* newNode = new Node(dest);
        newNode->next = adjLists[src];
        adjLists[src] = newNode;
        
    }
    
    void printGraph(){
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
    
    void BFS(int start){ //dequeue,print,check if neighbours visited,if not then visit&enqueue
        bool* visited = new  bool[numVertices];
    // visited is a pointer to bool type value
    //it is a ptr to dynamically allocated array consisting of bool values
        for(int i=0; i<numVertices; i++) visited[i] = false;
    
        Queue q(numVertices);
        visited[start] = true;
        q.enqueue(start);
    
        while(!q.isEmpty()){
            int curr = q.dequeue();
            cout<<curr<<" ";
        
            Node* temp = adjLists[curr];
            while(temp){
                if(!visited[temp->data]){
                    visited[temp->data] = true;
                    q.enqueue(temp->data);
                }
                temp = temp->next;
            }
        }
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
    
    cout<<vertexLine<<endl;
    cout<<edgeLine<<endl;
    
    int numV = 0;
    for(int i=0; i<vertexLine.length(); i++){
        if (vertexLine[i]>=48 && vertexLine[i]<=98){
            numV++;
        }
    }
    
    Graph g(numV);
    
    for(int i=0; i<edgeLine.length(); i++){
        if(edgeLine[i]=='('){
            int j = i+1;
            int src=0, dest=0;
            // stoi : string num1="",num2="";
            
            //extract first number
            while(edgeLine[j]!=','){
                src = src*10 + (edgeLine[j]-'0');
                j++;

                /*stoi: num1+=edgeLine[j];
                j++;*/
            }
            
            j++; //skip comma
            
            while(edgeLine[j]!=')'){
                dest = dest*10 + (edgeLine[j]-'0');
                j++;
                
                /* stoi: num2+=edgeLine[j];
                j++;*/
            }
            
            /* stoi: int src = stoi(num1);
            int dest = stoi(num2);*/
            
            g.addEdge(src, dest);
            i=j;
            
        }
        
    }
    cout<<"\nGraph\n";
    g.printGraph();
    cout<<"\nBFS from node 0\n";
    g.BFS(0);
    
    return 0;
    
}