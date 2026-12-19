#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        size_t targetLen = s.size();
        if (targetLen == 0) {
            return false;
        }

        size_t cursor = 0;

        for (const string& token : words) {
            size_t tokenLen = token.size();
            if (cursor + tokenLen > targetLen) {
                return false;
            }

            if (s.compare(cursor, tokenLen, token) != 0) {
                return false;
            }

            cursor += tokenLen;
            if (cursor == targetLen) {
                return true;
            }
        }

        return false;
    }
};