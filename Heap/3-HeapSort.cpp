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
// 0  1 2 3 4   5  6  7  8  9
// 3  5 8 9 10 11 13 14 18 70
void sortArr(int arr[], int n){
    
    for(int i=n-1; i>0; i--){ //i = 2
        swap(arr[i], arr[0]);
        Heapify(arr, 0, i);
    }
    
    
}

int main()
{
    //To sort the given array using heapsort, first build a maxHeap out of it
    int arr[] = {3,7,8,1,10,5};
    int n = sizeof(arr)/sizeof(arr[0]);
    
    BuildMaxHeap(arr, n);
    printMaxHeap(arr, n);
    cout<<endl;
    
    sortArr(arr, n);
    printMaxHeap(arr,n);
    

    return 0;
}