#include <iostream>
#include<fstream>
using namespace std;

class Node{
    public:
    int data;
    Node* next;
    
    Node(int c){
        data = c;
        next = nullptr;
    }
};

class LL{
    public:
    Node* head;
    Node* tail;
    int size;
    
    LL(){
        head = tail = nullptr;
        size = 0;
    }
    
    void insertAtEnd(int val){
        Node* temp = new Node(val);
        //if size=0
        if(!head) head = tail = temp;
        else{
            tail->next = temp;
            tail = temp;
        }
        size++;
    }
    
    void insertAtBegin(int val){
        Node* newNode  = new Node(val);
        if(!head) head = tail = newNode;
        else{
            newNode->next = head;
            head = newNode;
        }
        size++;
    }
    
    void insert(int val, int idx){
        if(idx < 0 || idx >size){
            cout<<"invalid"<<endl;
            return;
        }
        if(idx==0){
            insertAtBegin(val);
            return;
        }
        if(idx==size){
            insertAtEnd(val);
            return;
        }
        
        Node* temp = new Node(val);
        Node* t = head;
        
        for(int i=1; i<idx; i++){
            t = t->next;
        }
        
        temp->next = t->next;
        t->next = temp;
        
        size++;
    }
    
    void deleteByIdx(int idx){
        if(idx < 0 || idx >= size){
            cout<<"invalid"<<endl;
            return;
        }
        
        if(idx ==0){
            Node* toDel= head;
            head = head->next;
            if(!head) tail = nullptr;
            delete toDel;
            size--;
            return;
        }
        
        if(idx == size-1){
            Node* temp = head;
            while(temp->next!=tail){
                temp = temp->next;
            }
            delete tail;
            tail = temp;
            tail->next = NULL;
            size--;
            return;
        }
        
        Node* prev = head;
        for(int i=1; i<idx; i++){
            prev = prev->next;
        }
        Node* toDelete = prev->next;
        prev->next = toDelete->next;
        delete toDelete;
        size--;
        
    }
    
    void display() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << "->";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
    
    void deleteByVal(char val){
        if(!head) return;
        
        if(head->data == val){
            //delete at beg;
            Node* toDelete = head;
            head = head->next;
            if(!head) tail = NULL;
            delete toDelete;
            size--;
            return;
        }
        
        Node* prev = head;
        while(prev->next && prev->next->data!=val){
            prev = prev->next;
        }
        
        if(!prev->next) return;
        
        if(prev->next == tail){
            delete tail;
            tail = prev;
            tail->next = NULL;
            size--;
            return;
        }
        
        Node* toDel = prev->next;
        prev->next = toDel->next;
        delete toDel;
        size--;
        
    }
};


Node* mergeTwoLL(Node* a, Node* b){
    Node* ta = a;
    Node* tb = b;
    Node* c = new Node(100);
    Node* tc =c;
    
    while(ta && tb){
        if(ta -> data < tb->data){
            Node* t = new Node(ta->data);
            tc->next = t;
            tc = t;
            ta = ta->next;
        }
        else{
            NodE* t = new Node(tb->data);
            tc->next = t;
            tc = t;
            tb=tb->next;
        }
        
    }
    if(ta == nullptr){
        tc->next = tb;
    }else{
        tc->next = ta;
    }
    
    return c->next;
    
}

ListNode* mergeKLists(vector<ListNode*>& lists) {
    if(lists.empty()) return nullptr;

    ListNode* merged = nullptr;
    for(int i = 0; i < lists.size(); i++) {
        merged = mergeTwoLists(merged, lists[i]);
    }
    return merged;
}



int main()
{
    ofstream outfile("input.txt");
    outfile<<"[1,5, 9, 10, 13]";
    outfile.close();
    
    ifstream infile("input.txt");
    string list;
    getline(infile, list);
    
    
    LL l1;
    
    int n = list.size();
    
    for(int i=0; i<n; i++){
        if(list[i] >='0' && list[i] <='9'){
            int num = 0;
            while(i<n && list[i]>='0' && list[i] <='9'){
                num = num*10 + (list[i] - '0');
                i++;
            }
            
            l1.insertAtEnd(num);
        }
    }
    cout << "Linked list created from file: ";
    l1.display();
    cout<<endl;
    
    l1.head = reverseLL(l1.head);
    l1.display();
    
    middle(l1.head);
    
    
    
    return 0;
}

void display(Node* head){
    Node* temp = head;
    while(temp){
        cout<<temp->val;
        temp = temp->next;
    }
    cout<<endl;
}

void displayRec(Node* head){
    if(head==NULL) return;
    cout<<head->val<<" ";
    displayRec(head->next);

}

int main(){
    LinkedList ll;



}

----********-----------------------------
Node* reverseLL(Node* head){
    Node* prev = NULL;
    Node* N = nullptr;
    Node* curr = head;
    while(curr){
        N = curr->next;
        curr->next = prev;
        prev = curr;
        curr = N;
    }
    return prev;
}

void middle(Node* head){
    Node* slow = head;
    Node* fast = head;
    while(fast!=nullptr &&fast->next!=nullptr){
        slow = slow->next;
        fast = fast->next->next;
    }
    cout<<slow->data;
}
