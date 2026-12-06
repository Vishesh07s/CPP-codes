class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        int profit = 0;
        vector<vector<int>> dp(n+1,vector<int>(2,0));
        // base case -> if(ind == n) return 0;
        vector<int> prev(2,0);
        vector<int> curr(2,0);
        for(int ind = n-1; ind >= 0; ind--){
            for(int buy = 0; buy <= 1; buy++){
                if(buy){
                    profit = max(-prices[ind] + prev[0], prev[1]);
                }
                else{
                    profit = max(prices[ind] + prev[1], prev[0]);
                }
                curr[buy] = profit;
            }
            prev = curr;
        }
        return prev[1];
    }
};