
#include <stdio.h>
#include <stdlib.h>

#define MAX 105
#define MOD 1000000007

int locations[MAX];
long long dp[MAX][205];
int visited[MAX][205];

int n, finish;

long long solve(int city, int fuel)
{
    if (visited[city][fuel])
        return dp[city][fuel];

    visited[city][fuel] = 1;

    long long ways = 0;

    if (city == finish)
        ways = 1;

    for (int i = 0; i < n; i++) {

        if (i == city)
            continue;

        int cost = abs(locations[city] - locations[i]);

        if (cost <= fuel) {
            ways = (ways + solve(i, fuel - cost)) % MOD;
        }
    }

    dp[city][fuel] = ways;

    return ways;
}

int main()
{
    int start, fuel;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
        scanf("%d", &locations[i]);

    scanf("%d %d %d", &start, &finish, &fuel);

    printf("%lld\n", solve(start, fuel));

    return 0;
}
