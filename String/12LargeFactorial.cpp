#include<iostream>
using namespace std;

string multiply(string res, int x){
    string ans = "";
    int carry = 0;
    
    for(int i= res.length()-1; i>=0; i--){
        int digit = res[i]-'0';
        int product = digit*x +carry;
        ans = char((product%10)+'0') + ans;
        carry = product/10;
    }
    
    //add remaining carry
    while(carry>0){
        ans = char((carry%10)+'0') + ans;
        carry/=10;
    }
    
    return ans;
}

string fact(int num){
    string res="1";
    
    for(int i=2; i<=num; i++){
        res = multiply(res, i);
    }
    
    return res;
}

int main(){
    int n;
    cout<<"Enter the number you want the factorial for: "<<endl;
    cin>>n;
    
    string ans = fact(n);
    cout<<"The factorial: "<<ans<<endl;
    
}