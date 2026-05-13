#include<iostream>
using namespace std;

string addResults(string num1, string num2){
    string result ="";
    int carry = 0;
    
    //indexes 
    int i = num1.size()-1;
    int j = num2.size()-1;
    
    while(i>=0 || j>=0 || carry){
        int digit1 = (i>=0)? num1[i--]-'0' : 0; //ascii-ascii = int
        int digit2 = (j>=0)? num2[j--]-'0' : 0;
        
        int sum = digit1 + digit2 + carry;
        result = char(sum%10 + '0') + result; 
        carry = sum/10;
    
    }
    
    return result;

}

string subtractStrings(string s1, string s2){
    string result = "";
    int i = s1.size()-1;
    int j = s2.size()-1;
    int borrow = 0;
    
    while(i>=0){
        int digit1 = s1[i--]-'0';
        int digit2 = (j>=0)? s2[j--]-'0' : 0;
        
        digit1-=borrow;
        
        if(digit1 < digit2){
            digit1+=10;
            borrow = 1;
        }else{
            borrow = 0;
        }
        
        result = char((digit1-digit2)+'0')+result;

    }
    //remove leading zeroes
    int k =0;
    while(k < result.size()-1 && result[k] == '0') k++;
    return result.substr(k);
    
    //alternate:
    /*string cleanResult = "";
    bool leadingZero = true;
    
    for (int i = 0; i < result.size(); i++) {
        if (leadingZero && result[i] == '0') continue;
        leadingZero = false;
        cleanResult += result[i];
    }
    
    if (cleanResult == "") return "0";
    return cleanResult;*/

    
}

int main(){
    string s1;
    cin>>s1;
    string s2;
    cin>> s2;
    
    cout<<s1<<" + "<<s2<<" = "<<addResults(s1,s2)<<endl;
    cout<<s1<<" - "<<s2<<" = "<<subtractStrings(s1,s2);
    
}