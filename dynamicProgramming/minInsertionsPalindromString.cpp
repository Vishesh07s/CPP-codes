class Solution
{
public:
  int LPS(int n, string s1, string s2, vector<vector<int>> &dp)
  {
    for (int i = 0; i <= n; i++)
    {
      dp[i][0] = 0;
    }
    for (int i = 0; i <= n; i++)
    {
      dp[0][i] = 0;
    }

    for (int i = 1; i <= n; i++)
    {
      for (int j = 1; j <= n; j++)
      {
        if (s1[i - 1] == s2[j - 1])
        {
          dp[i][j] = 1 + dp[i - 1][j - 1];
        }
        else
        {
          dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
      }
    }
    return dp[n][n];
  }
  int minInsertions(string s)
  {
    int n = s.size();
    string s2 = s;
    reverse(s2.begin(), s2.end());
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    int lps = LPS(n, s, s2, dp);
    return n - lps;
  }
};