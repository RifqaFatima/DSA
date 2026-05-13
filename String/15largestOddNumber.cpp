#include <iostream>
using namespace std;

string largestOddNumber(const string &num) {
    int lastOddIndex = -1;

    // Traverse from right to left to find last odd digit
    for (int i = num.length() - 1; i >= 0; --i) {
        char c = num[i];
        if (c == '1' || c == '3' || c == '5' || c == '7' || c == '9') {
            lastOddIndex = i;
            break;
        }
    }

    if (lastOddIndex == -1) return "";  // No odd digit found

    // Manually build the substring from 0 to lastOddIndex
    string result = "";
    for (int i = 0; i <= lastOddIndex; ++i) {
        result += num[i];
    }

    return result;
}
