#include <iostream>
using namespace std;

string reverseWords(string &s){
    string result = "";
    int i = s.length()-1;
    
    while(i>=0){
        while(i>=0 &&s[i]==' ')i--;
        
        if(i<0) break;
        
        int end = i;
        while(i>=0 && s[i]!=' ') i--;
        int start = i+1;
        
        if(!result.empty()) result+=" ";
        
        for(int j=start; j<=end; j++){
            result+=s[j];
        }
    }
    return result;
}

int main() {
    string s1 = "  hello   world  ";
    cout << "[" << reverseWords(s1) << "]" << endl;  // Output: "[world hello]"

    string s2 = "the sky is blue";
    cout << "[" << reverseWords(s2) << "]" << endl;  // Output: "[blue is sky the]"

    return 0;
}
