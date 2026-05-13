class Solution {
  public:
    // Function to perform case-specific sorting of strings.
    string caseSort(string s, int n){
        
        int upper[26] = {0};
        int lower[26] = {0};
        
        for(int i=0; i<n; i++){
            if(s[i] >= 'A' && s[i] <= 'Z'){
                upper[s[i] - 'A']++;
            }else if (s[i] >= 'a' && s[i] <= 'z') {
                lower[s[i] - 'a']++;
            }
        }
        
        int hi=0;
        int lo = 0;
        for(int i=0; i<n; i++){
            if(s[i] >= 'A' && s[i] <= 'Z'){
                while(upper[hi] == 0) hi++;
                s[i] = hi+'A';
                upper[hi]--;
            }else if (s[i] >= 'a' && s[i] <= 'z') {
            while (lower[lo] == 0) {
                lo++;
            }
            s[i] = 'a' + lo;
            lower[lo]--;
            }
        }
        
        return s;
    
    }
};