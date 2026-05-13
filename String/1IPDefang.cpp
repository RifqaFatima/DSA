#include <iostream>
using namespace std;

string defangIP(string address){
    int index = 0;
    string ans;
    while(index<address.size()){
        if(address[index]=='.'){
            ans+="[.]";
        }else{
            ans+=address[index];
        }
        index++;
    }
    return ans;
}

int main()
{
    string address;
    cin>>address;
    cout<<"The given IP address is: "<<address<<endl;
    cout<<"The defanged IP address is: "<<defangIP(address);
    

    
}