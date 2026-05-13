#include <iostream>
using namespace std;

void Heapify(int arr[], int i, int n){
    int largest = i;
    int left = 2*i +1;
    int right = 2*i +2;
    
    while(left<n && arr[left] > arr[largest]){
        largest = left;
    }
    
    while(right <n && arr[right] > arr[largest]){
        largest = right;
    }
    
    if(largest!=i){
        swap(arr[i], arr[largest]);
        Heapify(arr, largest, n);
    }
}

void BuildMaxHeap(int arr[], int n){
    //using step down 
    for(int i = n/2 -1; i>=0; i--){
        Heapify(arr, i, n);
    }
}

void printMaxHeap(int arr[], int n){
    for(int i=0; i<n; i++){
        cout<<arr[i]<<" ";
    }
    
}

int main()
{
    int arr[] = {3,7,8,1,10,5};
    int n = sizeof(arr)/sizeof(arr[0]);
    
    BuildMaxHeap(arr, n);
    printMaxHeap(arr, n);
    

    return 0;
}