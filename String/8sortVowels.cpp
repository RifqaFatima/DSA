#include<iostream>
using namespace std;

// extract all vowels into a new string
// sort vowel string
//replace the vowels in the og string 
bool isVowel(char c){
    return c=='a'|| c=='e' || c=='i' || c=='o' || c=='u'||
    c=='A' || c=='E' || c=='I' || c=='O'|| c=='U';
    
}
string sortVowels(string s){
    string vowels = "";
    
    //collect all vowels
    for(int i=0; s[i]!='\0'; i++){
        if(isVowel(s[i])){
            vowels+=s[i];
        }
    }
    
    //sort the vowels string
    for(int i=0; i<vowels.length(); i++){
        for(int j=i+1; j<vowels.length(); j++){
            if(vowels[i] > vowels[j]){
                char temp = vowels[i];
                vowels[i] = vowels[j];
                vowels[j] = temp;
            }
        }
    }
    
    //replace vowels in og string with sorted vowels
    int vowelIndex = 0;
    for(int i=0; s[i]!='\0'; i++){
        if(isVowel(s[i])){
            s[i] = vowels[vowelIndex++];
        }
    }
    return s;
    
}

int main() {
    string s;
    cout << "Enter a string: ";
    getline(cin, s);  // supports spaces too

    string result = sortVowels(s);
    cout << "Result: " << result << endl;

    return 0;
}