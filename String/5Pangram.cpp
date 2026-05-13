#include<iostream>
using namespace std;

bool checkIfPangram(string sentence) {
    int arr[26] = {0};
    
    for(int i=0; i<sentence.size(); i++){
        arr[sentence[i] - 'a'] = 1;
    }
    
    for(int i=0; i<26; i++){
        if(arr[i] == 0){
            return 0;
        }
                            
    }
    
    return true;
}
int main()
{
    string s;
    getline(cin, s);
    cout<<s<<endl;
    if(checkIfPangram(s)){
        cout<<"yes"<<endl;
    }else{
        cout<<"no"<<endl;
    }
    
    

    return 0;
}