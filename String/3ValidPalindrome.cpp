#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(string s) {
    string cleaned = "";

    // Step 1: Clean the string
    for (int i = 0; i < s.length(); i++) {
        char c = s[i];

        // Keep only letters and numbers
        if ((c >= 'A' && c <= 'Z')) {
            cleaned += (c + 32); // convert to lowercase manually
        } else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            cleaned += c;
        }
    }

    // Step 2: Check if cleaned string is a palindrome
    int left = 0;
    int right = cleaned.length() - 1;

    while (left < right) {
        if (cleaned[left] != cleaned[right]) {
            return false;
        }
        left++;
        right--;
    }

    return true;
}

int main() {
    string s = "A man, a plan, a canal: Panama";

    if (isPalindrome(s)) {
        cout << "true\n";
    } else {
        cout << "false\n";
    }

    return 0;
}


//ALTERNATE with library:
#include <iostream>
#include <string>
#include <cctype>  // for isalnum, tolower
using namespace std;

bool isPalindrome(string s) {
    string cleaned;

    // Step 1: Clean the string (keep only alphanumeric and convert to lowercase)
    for (char c : s) {
        if (isalnum(c)) {
            cleaned += tolower(c);
        }
    }

    // Step 2: Check if the cleaned string is a palindrome
    int left = 0, right = cleaned.size() - 1;
    while (left < right) {
        if (cleaned[left] != cleaned[right]) {
            return false;
        }
        left++;
        right--;
    }

    return true;
}

int main() {
    string s = "A man, a plan, a canal: Panama";

    if (isPalindrome(s)) {
        cout << "true" << endl;
    } else {
        cout << "false" << endl;
    }

    return 0;
}
