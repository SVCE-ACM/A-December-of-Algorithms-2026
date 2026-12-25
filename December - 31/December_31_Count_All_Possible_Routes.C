#include <stdio.h>
#include <stdlib.h>

#define MOD 1000000007LL

int n, finishCity;
int locations[100];
long long memo[100][201];
int seen[100][201];

long long solve(int city, int fuel)
{
    if (seen[city][fuel]) return memo[city][fuel];
    seen[city][fuel] = 1;

    long long result = (city == finishCity) ? 1 : 0;

    for (int next = 0; next < n; next++)
    {
        if (next == city) continue;

        long long cost = llabs((long long)locations[city] - locations[next]);
        if (cost <= fuel)
        {
            result = (result + solve(next, fuel - (int)cost)) % MOD;
        }
    }

    memo[city][fuel] = result;
    return result;
}

int main(void)
{
    int start, fuel;
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
        scanf("%d", &locations[i]);

    scanf("%d %d %d", &start, &finishCity, &fuel);

    printf("%lld\n", solve(start, fuel));
    return 0;
}
