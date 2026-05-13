#include<iostream>
#include<ctime> //for time()
#include<cstdlib> //for rand() and srand()
using namespace std;

//You have a deck of 52 cards. Create a random number generator to shuffle them.

void shuffle(int card[], int n){

    srand(time(0)); //initialize seed randomly
    for(int i = 0; i<n; i++){
        int r = i + (rand()%(52-i));
        cout<<r<<" ";
        swap(card[i], card[r]);
    }
    cout<<endl;


}

int main(){
    
    //array from 0 to 51
    int arr[52];

    //fill the array using loop
    for(int i=0; i<5; i++){
        arr[i] = i;
    }

    shuffle(arr, 52);

    //print all the shuffled elements
    for(int i = 0; i<52; i++){
        cout<<arr[i]<<" ";
    }

    return 0;



}