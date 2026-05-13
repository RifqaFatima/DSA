#include<iostream>
using namespace std;

class Node{
    public:
    Node* next;
    Node* prev;
    int val;

    Node(int val){
        this-> val = val;
        this->next = NULL;
        this->prev = NULL;
    }

};

class LinkedList{
    Node* head;
    Node* tail;
    int size =0;
    LinkedList(){
        head=tail=NULL;
        int size = 0;
    }

    void insertAtTail(int val){
        Node* temp = new Node(val);
        if(!head) head=tail=temp;
        else{
            tail->next = temp;
            temp->prev = tail;
            tail = temp;
        }
        size++;
    }

    void insertAtHead(int val){
        Node* temp = new Node(val);
        if(!head) head = tail = temp;
        else{
            temp->next = head;
            head->prev = temp;
            head = temp;
        }
        size++;
    }

    void insertAtIdx(int idx, int val){
        if(idx<0 || idx>size) cout<<"nope"<<endl;
        
        if(idx==0) insertAtHead(val);
        if(idx==size) insertAtTail(val);
        else{
            Node* t = head;
            for(int i=1; i<idx; i++){
                t = t->next;
            }
            Node* temp = new Node(val);
            temp->next = t->next;
            t->next = temp;
            temp->prev = t;
            size++;

        }
    }



};