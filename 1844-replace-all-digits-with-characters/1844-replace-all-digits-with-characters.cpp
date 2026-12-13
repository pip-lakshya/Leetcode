class Solution {
public:
    char shiftc(char c, int n) {
        return c + n;
    }

    string replaceDigits(string s) {
        
        for (int i = 0; i + 1 < s.size(); i += 2) {
            s[i + 1] = shiftc(s[i], s[i + 1] - '0');
        }
        return s;
    }
};