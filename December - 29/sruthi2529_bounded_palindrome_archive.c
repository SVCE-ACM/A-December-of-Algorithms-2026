#include <stdio.h>
#include <string.h>
char s[2001];
int pal[2001][2001], dp[2001];
long long ways[2001];
int main()
{
    int l, n, i, j, k;
    scanf("%s", s);
    scanf("%d", &l);
    n = strlen(s);
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
            pal[i][j] = 0;
    }
    for(i = 0; i < n; i++)
        pal[i][i] = 1;
    for(i = 0; i < n - 1; i++)
    {
        if(s[i] == s[i + 1])
            pal[i][i + 1] = 1;
    }
    for(k = 3; k <= n; k++)
    {
        for(i = 0; i <= n - k; i++)
        {
            j = i + k - 1;
            if(s[i] == s[j] && pal[i + 1][j - 1] == 1) 
                pal[i][j] = 1;
        }
    }
    for(i = 0; i <= n; i++)
    {
        dp[i] = 1000000;
        ways[i] = 0;
    }
    dp[0] = 0;
    ways[0] = 1;
    for(i = 1; i <= n; i++)
    {
        for(j = 1; j <= l && j <= i; j++)
        {
            if(pal[i - j][i - 1] == 1)
            {
                if(dp[i - j] + 1 < dp[i])
                {
                    dp[i] = dp[i - j] + 1;
                    ways[i] = ways[i - j];
                }
                else if(dp[i - j] + 1 == dp[i])
                {
                    ways[i] = (ways[i] + ways[i - j]) % 1000000007;
                }
            }
        }
    }
    printf("%d %lld", dp[n], ways[n]);
    return 0;
}