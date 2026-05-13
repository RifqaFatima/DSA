#include<iostream> //for cout
using namespace std;

class Node{
    public:
    int val;
    Node* next;

    Node(int val){
        this->val = val;
        next = NULL;
    }

};





void printLL(Node* head){
    Node* temp = head;
    while(temp){
        cout<<(temp->val)<<" ";
        temp = temp->next;
    }
}

Node* mergeLL(Node* a, Node* b){
    Node* c = new Node(100);
    Node* temp = c;
    while(a!=NULL && b!=NULL){
        if(a->val <= b->val){
            temp->next = a;
            a=a->next;
            temp = temp->next;
        }

        else{
            temp->next = b;
            b=b->next;
            temp = temp->next;
        }
    }
    if(a==NULL){
        temp->next = b;
    }
    if(b==NULL){
        temp->next = a;
    }

    return c->next;
}

int main(){
    Node* h1 = new Node(1);
    Node* b = new Node(5);
    Node* c = new Node(7);
    h1->next = b;
    b->next = c;

    Node* h2 = new Node(2);
    h2->next = new Node(6);
    h2->next->next = new Node(8);

    cout<<"Sorted LL1: ";
    printLL(h1);
    cout<<endl;

    cout<<"Sorted LL2: ";
    printLL(h2);

    Node* h3 = mergeLL(h1, h2);

    cout<<"Merged LL: ";
    printLL(h3);

    return 0;



    

}

vector<Node*