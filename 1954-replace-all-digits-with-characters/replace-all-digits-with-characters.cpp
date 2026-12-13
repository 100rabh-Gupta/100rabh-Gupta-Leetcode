class Solution {
public:
    string replaceDigits(string s) {
           for(int i=1; i<s.size(); i+=2){
            s[i] += s[i-1]-'0';     // Digit at i becomes the letter at i-1 shifted by that digit
        }
        return s;
    }
};