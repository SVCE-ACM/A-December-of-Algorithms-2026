#include <stdio.h>
int main()
{
    int L, m, i, j, k, temp;
    int a[102];
    long long dp[102][102];
    scanf("%d %d", &L, &m);
    a[0] = 0;
    a[m + 1] = L;
    for(i = 1; i <= m; i++)
        scanf("%d", &a[i]);
    for(i = 1; i <= m; i++)
    {
        for(j = i + 1; j <= m; j++)
        {
            if(a[i] > a[j])
            {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }
    }
    for(i = 0; i <= m + 1; i++)
    {
        for(j = 0; j <= m + 1; j++)
            dp[i][j] = 0;
    }
    for(i = m; i >= 0; i--)
    {
        for(j = i + 2; j <= m + 1; j++)
        {
            dp[i][j] = (long long)L * L * m;
            for(k = i + 1; k < j; k++)
            {
                long long cost =
                    (long long)(a[j] - a[i]) *
                    (a[j] - a[i]) +
                    dp[i][k] + dp[k][j];
                if(cost < dp[i][j])
                    dp[i][j] = cost;
            }
        }
    }
    printf("%lld", dp[0][m + 1]);
    return 0;
}