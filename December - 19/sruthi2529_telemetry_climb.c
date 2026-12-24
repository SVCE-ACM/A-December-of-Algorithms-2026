#include <stdio.h>
int main()
{
    int n, i, j;
    int a[2000];
    int dp[2000], ways[2000];
    scanf("%d", &n);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for(i = 0; i < n; i++)
    {
        dp[i] = 1;
        ways[i] = 1;
        for(j = 0; j < i; j++)
        {
            if(a[j] < a[i])
            {
                if(dp[j] + 1 > dp[i])
                {
                    dp[i] = dp[j] + 1;
                    ways[i] = ways[j];
                }
                else if(dp[j] + 1 == dp[i])
                {
                    ways[i] = (ways[i] + ways[j]) % 1000000007;
                }
            }
        }
    }
    int max = 0, count = 0;
    for(i = 0; i < n; i++)
    {
        if(dp[i] > max)
        {
            max = dp[i];
            count = ways[i];
        }
        else if(dp[i] == max)
        {
            count = (count + ways[i]) % 1000000007;
        }
    }
    printf("%d %d", max, count);
    return 0;
}