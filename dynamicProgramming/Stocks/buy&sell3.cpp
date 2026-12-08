class Solution
{
public:
    // RECURSIVE
    int f(int ind, int buy, int cap, vector<int> &prices, int n)
    {
        if (ind == n)
            return 0;
        if (cap == 0)
            return 0;
        int profit = 0;
        if (buy)
        {
            int buy = -prices[ind] + f(ind + 1, 0, cap, prices, n);
            int notBuy = f(ind + 1, 1, cap, prices, n);
            profit = max(buy, notBuy);
        }
        else
        { // sell case
            int sell = prices[ind] + f(ind + 1, 1, cap - 1, prices, n);
            int notSell = f(ind + 1, 0, cap, prices, n);
            profit = max(sell, notSell);
        }
        return profit;
    }
    int maxProfit(vector<int> &prices)
    {
        // TABULATION
        int n = prices.size();
        int profit = 0;
        // cap can be either 2,1,0
        // buy can be wither 0 or 1
        // index -> n
        vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(2, vector<int>(3, 0))); // 3D DP
        for (int i = 0; i < 2; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                dp[n][i][j] = 0;
            }
        }
        for (int ind = 0; ind <= n; ind++)
        {
            for (int j = 0; j < 2; j++)
            {
                dp[ind][j][0] = 0;
            }
        }
        for (int ind = n - 1; ind >= 0; ind--)
        {
            for (int buy = 0; buy < 2; buy++)
            {
                for (int cap = 1; cap < 3; cap++)
                {
                    if (buy)
                    {
                        int buy = -prices[ind] + dp[ind + 1][0][cap];
                        int notBuy = dp[ind + 1][1][cap];
                        profit = max(buy, notBuy);
                    }
                    else
                    { // sell case
                        int sell = prices[ind] + dp[ind + 1][1][cap - 1];
                        int notSell = dp[ind + 1][0][cap];
                        profit = max(sell, notSell);
                    }
                    dp[ind][buy][cap] = profit;
                }
            }
        }
        return dp[0][1][2];
    }
};

// TABULATION (N * 4) method

#include <bits/stdc++.h>

int f(int ind, int tranNo, vector<int> &arr, int n)
{
    if (ind == n)
        return 0;
    if (tranNo == 4)
        return 0;
    if (tranNo % 2 == 0) // buy
    {
        return max(-arr[ind] + f(ind + 1, tranNo + 1, arr, n), f(ind + 1, tranNo, arr, n));
    }
    return max(arr[ind] + f(ind + 1, tranNo + 1, arr, n), f(ind + 1, tranNo, arr, n));
}

int maxProfit(vector<int> &prices)
{
    int n = prices.size();

    vector<vector<int>> dp(n + 1, vector<int>(4, 0));

    for (int i = n - 1; i >= 0; i--)
    {
        for (int tno = 0; tno < 4; tno++)
        {
            if (tno % 2 == 0)
            {
                dp[i][tno] = max(-prices[i] + dp[i + 1][tno + 1], dp[i + 1][tno]);
            }
            else
            {
                dp[i][tno] = max(prices[i] + dp[i + 1][tno + 1], dp[i + 1][tno]);
            }
        }
    }
    return dp[0][0];
}