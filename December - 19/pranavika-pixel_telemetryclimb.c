#include <stdio.h>

#define MOD 1000000007

int main()
{
    int n, a[2000];
    int dp[2000], ways[2000];

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);

        dp[i] = 1;
        ways[i] = 1;
    }

    int maxLen = 0;
    long long totalWays = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (a[j] < a[i])
            {
                if (dp[j] + 1 > dp[i])
                {
                    dp[i] = dp[j] + 1;
                    ways[i] = ways[j];
                }
                else if (dp[j] + 1 == dp[i])
                {
                    ways[i] = (ways[i] + ways[j]) % MOD;
                }
            }
        }

        if (dp[i] > maxLen)
        {
            maxLen = dp[i];
            totalWays = ways[i];
        }
        else if (dp[i] == maxLen)
        {
            totalWays = (totalWays + ways[i]) % MOD;
        }
    }

    printf("%d %lld", maxLen, totalWays);

    return 0;
}