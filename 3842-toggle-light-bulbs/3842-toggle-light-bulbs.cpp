class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        map<int,int> dp;
        for(int bulb:bulbs){
            if(dp.count(bulb)){
                dp.erase(bulb);
            }else{
                dp[bulb]=1;
            }
        }
        vector<int> res;
        for (const auto& [key, value] : dp){
            res.push_back(key);
        }
        
        return res;
    }
};