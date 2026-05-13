#include<iostream>
using namespace std;

//count freq of each ch 
//find max freq and max idx
//use maxidx to find the ch the maxfreq corresponds to
//then add that ch to the result maxfreq times


string freqSort(string s){
    int freq[62] = {0}; // first 10 numbers, then next 26 upper, next 26 lower.
    
    //count the frequency of all the ch in the string
    for(int i=0; s[i]!='\0'; i++){
        char c = s[i];
        
        if(c >= '0' && c<='9'){
            freq[c-'0']++;
        }
        
        else if(c >= 'A' && c <= 'Z'){
            freq[c-'A' + 10]++;
        }
        
        else if(c >= 'a' && c <= 'z'){
            freq[c-'a' + 36]++;
        }
    }
     string result = "";
    
    while(true){
        int maxFreq = 0;
        int maxidx = -1;
        //max freq charecter
        for(int i=0; i<62; i++){
            if(freq[i] > maxFreq){
                maxFreq = freq[i];
                maxidx = i;
            }
        }
        
        if(maxFreq==0) break;
        
        char ch;
        if(maxidx < 10){
            ch = maxidx+ '0';
        }else if(maxidx  < 36){
            ch = (maxidx-10) + 'A';
        }else{
            ch = 'a' + (maxidx - 36);
        }
        
        for(int i=0; i<maxFreq; i++){
            result+=ch;
            
        }
        freq[maxidx] = 0;
    }
    return result;
}

int main(){
    string s;
    getline(cin, s);
    cout<<freqSort(s)<<"\n";
    return 0;
 
}