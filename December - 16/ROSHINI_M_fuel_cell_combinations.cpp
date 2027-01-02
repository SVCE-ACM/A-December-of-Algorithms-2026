#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

void coinChange(const vector<int>& coins,
                vector<long long>& res,
                int amt)
{
    int n = coins.size();
    vector<vector<long long>> dp(n, vector<long long>(amt + 1, 0));

    // Count the number of combinations.
    for (int i = 0; i < n; i++)
        dp[i][0] = 1;

    for (int j = 1; j <= amt; j++)
        dp[0][j] = (j % coins[0] == 0) ? 1 : 0;

    for (int i = 1; i < n; i++)
    {
        for (int j = 1; j <= amt; j++)
        {
            if (j < coins[i])
                dp[i][j] = dp[i - 1][j];
            else
                dp[i][j] = (dp[i - 1][j] + dp[i][j - coins[i]]) % MOD;
        }
    }

    res[1] = dp[n - 1][amt];

    // Find the minimum number of coins.
    for (int i = 0; i < n; i++)
        dp[i][0] = 0;

    for (int j = 1; j <= amt; j++)
        dp[0][j] = (j % coins[0] == 0) ? j / coins[0] : amt + 1;

    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j <= amt; j++)
        {
            if (j < coins[i])
                dp[i][j] = dp[i - 1][j];
            else
                dp[i][j] = min(dp[i - 1][j], 1 + dp[i][j - coins[i]]);
        }
    }

    res[0] = dp[n - 1][amt];
    if (res[0] == amt + 1)
        res[0] = -1;
}

int main()
{
    int n, target;
    cin >> n >> target;

    vector<int> coins(n);
    for (int i = 0; i < n; i++)
        cin >> coins[i];

    vector<long long> res(2);
    coinChange(coins, res, target);

    cout << res[0] << ' ' << res[1];
    return 0;
}