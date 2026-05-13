#include<iostream>
using namespace std;


class MaxHeap{
    public:
    int* arr; // ptr to an int val or an array of int values
    int size;
    int capacity;
    
    MaxHeap(int n){
        arr = new int[n];
        size = 0;
        capacity = n;
    }
    
    //insert into MaxHeap
    void insert(int value){
        if(size==capacity){
            cout<<"overflow\n";
            return;
        }else{
            arr[size] = value;
            int index = size;
            size++;
            
            while(index > 0 && arr[(index-1)/2] < arr[index]){
            swap(arr[index] , arr[(index-1)/2]);
            index = (index-1)/2;
            }
        }
        
        
    }
    
    void print(){
        for(int i=0; i<size; i++){
            cout<<arr[i]<<" ";
        }
    }
    
    void Heapify(int index){
        int largest = index;
        int left = 2*index + 1;
        int right = 2*index + 2;
        
        if(left< size && arr[left] > arr[largest]){
            largest = left;
        }
        
        if(right < size && arr[right] > arr[largest]){
            largest = right;
        }
        
        if(largest!=index){
            swap(arr[index], arr[largest]);
            Heapify(largest);
        }
    }
    
    void deleteNode(){
        if(size==0){
            cout<<"Heap underflow\n";
            return;
        }
        
        cout<<arr[0]<<" deleted from heap\n";
        arr[0] = arr[size-1];
        size--;
        
        if(size==0) return;
        
        Heapify(0);
        
    }
    
};

int main()
{
    int n;
   cout<<"How many elements do you want?"<<endl;
   cin>>n;
   
   MaxHeap h(n);
   for(int i=0; i<n; i++){
       int val;
       cin>> val;
       h.insert(val);
   }
   h.print();
   cout<<endl;
   h.deleteNode();
   h.print();
   

    return 0;
}
