class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n= nums.size();
        vector<int> pref(n,1);
        vector<int> suff(n,1);
        for(int i=1;i<n;i++){
            pref[i]=pref[i-1]*nums[i-1];
            suff[n-i-1]=suff[n-i]*nums[n-i];
        }
        vector<int> result(n);
        for(int j=0;j<n;j++){
            result[j] = pref[j] * suff[j];
        }
        return result;
    }
};