#include <stdio.h>

#define MOD 1000000007
#define INF 1000000000

int main()
{
    int n, T;
    int coins[12];

    scanf("%d %d", &n, &T);

    for (int i = 0; i < n; i++)
        scanf("%d", &coins[i]);

    long long ways[10001] = {0};
    int dp[10001];

    for (int i = 0; i <= T; i++)
        dp[i] = INF;

    ways[0] = 1;
    dp[0] = 0;

    for (int i = 0; i < n; i++)
    {
        int c = coins[i];

        for (int j = c; j <= T; j++)
        {
            ways[j] = (ways[j] + ways[j - c]) % MOD;

            if (dp[j - c] != INF && dp[j - c] + 1 < dp[j])
                dp[j] = dp[j - c] + 1;
        }
    }

    if (dp[T] == INF)
        printf("-1 0");
    else
        printf("%d %lld", dp[T], ways[T]);

    return 0;
}