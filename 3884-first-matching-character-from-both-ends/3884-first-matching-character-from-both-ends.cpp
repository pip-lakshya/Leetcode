class Solution {
public:
    int firstMatchingIndex(string s) {
        int ans=99999;
        int n=s.size();
        for(int i=0;i<n;i++){
            if(s[i]==s[n-i-1]){
                ans=min(ans,i);
            }
        }
        if(ans==99999) return -1;
        
        return ans;
    }
};