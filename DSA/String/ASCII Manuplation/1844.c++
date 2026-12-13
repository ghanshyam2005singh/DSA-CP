// char c = 'a';
// c = c + 1;
// cout << c;
// char c = 'a';
// int x = 5;

// char result = c + x;

// cout << result;  // f

// You need to replace every odd-indexed digit with:
// \[
// s[i] = s[i-1] + \text{digit}
// \]

// But remember, s[i] is a character like '1', not the integer 1.

// To convert a digit character into an integer, subtract '0':
// int digit = s[i] - '0';


// For example:
// '5' - '0' = 5


class Solution {
public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.length(); i += 2) {
            int digit = s[i] - '0';
            s[i] = s[i - 1] + digit;
        }

        return s;
    }
};
