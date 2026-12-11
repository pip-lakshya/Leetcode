class Solution {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        unordered_set<int> s;
        int n=nums.size();
        for(int i=0;i<n;i++){
            s.insert(nums[i]);
        }
        vector<int> result;
        for(int i=1;i<=n;i++ ){
            if(!s.count(i)){
                result.push_back(i);
            }
        }
        return result;
    }
};