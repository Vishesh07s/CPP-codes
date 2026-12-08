class Solution
{
public:
  // exactly same as BUY & SELL STOCKS 3
  int maxProfit(int k, vector<int> &prices)
  {
    int n = prices.size();
    int profit = 0;
    // cap can be either 2,1,0
    // buy can be wither 0 or 1
    // index -> n
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(2, vector<int>(k + 1, 0))); // 3D DP

    for (int ind = n - 1; ind >= 0; ind--)
    {
      for (int buy = 0; buy < 2; buy++)
      {
        for (int cap = 1; cap <= k; cap++)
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
    return dp[0][1][k];
  }
};

// TABULATION METHOD 2

class Solution
{
public:
  int maxProfit(int k, vector<int> &prices)
  {
    int n = prices.size();

    vector<vector<int>> dp(n + 1, vector<int>(2 * k, 0));

    for (int i = n - 1; i >= 0; i--)
    {
      for (int tno = 0; tno < 2 * k; tno++)
      {

        if (tno % 2 == 0)
        { // Buy
          dp[i][tno] = max(
              -prices[i] + dp[i + 1][tno + 1],
              dp[i + 1][tno]);
        }
        else
        { // Sell
          dp[i][tno] = max(
              prices[i] + dp[i + 1][tno + 1],
              dp[i + 1][tno]);
        }
      }
    }

    return dp[0][0];
  }
};
