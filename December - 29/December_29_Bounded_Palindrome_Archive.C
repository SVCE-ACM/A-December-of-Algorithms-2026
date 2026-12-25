#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MOD 1000000007LL
#define MAXN 2005

int main(void)
{
    static char s[MAXN];
    int limit;
    scanf("%2000s", s);
    scanf("%d", &limit);

    int n = (int)strlen(s);
    static unsigned char pal[MAXN][MAXN];
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            pal[i][j] = (s[i] == s[j]) && (j - i < 2 || pal[i + 1][j - 1]);

    int *dp = malloc((size_t)(n + 1) * sizeof(int));
    long long *ways = calloc((size_t)(n + 1), sizeof(long long));
    if (!dp || !ways) return 1;

    for (int i = 0; i <= n; i++) dp[i] = n + 1;
    dp[0] = 0;
    ways[0] = 1;

    for (int end = 1; end <= n; end++)
    {
        int beginMin = end - limit;
        if (beginMin < 0) beginMin = 0;

        for (int begin = beginMin; begin < end; begin++)
        {
            if (!pal[begin][end - 1]) continue;

            int candidate = dp[begin] + 1;
            if (candidate < dp[end])
            {
                dp[end] = candidate;
                ways[end] = ways[begin];
            }
            else if (candidate == dp[end])
            {
                ways[end] = (ways[end] + ways[begin]) % MOD;
            }
        }
    }

    printf("%d %lld\n", dp[n], ways[n]);
    free(dp); free(ways);
    return 0;
}
