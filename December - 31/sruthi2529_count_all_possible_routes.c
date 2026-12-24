#include <stdio.h>
#include <stdlib.h>
int main()
{
    int n, i, j, start, finish, fuel;
    int a[100];
    long long dp[100][201] = {0};
    scanf("%d", &n);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    scanf("%d %d %d", &start, &finish, &fuel);
    dp[start][fuel] = 1;
    for(i = fuel; i >= 0; i--)
    {
        for(j = 0; j < n; j++)
        {
            for(int k = 0; k < n; k++)
            {
                if(j != k)
                {
                    int cost = abs(a[j] - a[k]);
                    if(i >= cost)
                    {
                        dp[k][i - cost] = (dp[k][i - cost] + dp[j][i]) % 1000000007;
                    }
                }
            }
        }
    }
    long long answer = 0;
    for(i = 0; i <= fuel; i++)
    {
        answer = (answer + dp[finish][i]) % 1000000007;
    }
    printf("%lld", answer);
    return 0;
}
