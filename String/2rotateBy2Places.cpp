#include<iostream>
using namespace std;

bool isRotated(string& s1, string& s2) {
    int len = s1.size();
    if(len!=s2.size()) return false;
        
    string clkws(len, ' '); //initialise with spaces
    string aclkws(len, ' ');//initialise with spaces
        
    for(int i=0; i<len; i++){
        //clockwise:
        clkws[(i+2)%len] = s1[i];
            
        //anticlockwise
        aclkws[(i-2 + len)%len] = s1[i];
    }
        
    return s2==clkws|| s2==aclkws;
             
}

//alternate
bool isRotated(string& s1, string& s2){
    int len = s1.size();
    if(len!=s2.size || len<2) return false;

    string clkwise = s1.substr(len-2) + s1.substr(0,len-2);
    string aclkwise = s1.substr(2) + s1.substr(0, 2);

    return s2==clkwise || s2==aclkwise;
}

int main(){
    string s1 = "amazon";
    string s2 = "onamaz";
    
    cout<<s1<<endl<<s2<<endl;
    
    if(isRotated(s1,s2)){
        cout<<"yup"<<endl;
    }else{
        cout<<"no\n";
    }
    
}
    
    
    
    
    
    
    