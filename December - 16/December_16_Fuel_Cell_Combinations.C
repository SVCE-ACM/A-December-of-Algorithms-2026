#include <stdio.h>
#include <stdlib.h>

#define MOD 1000000007LL
#define INF 1000000000

int main(void)
{
    int n, target;
    scanf("%d %d", &n, &target);

    int *coins = malloc((size_t)n * sizeof(int));
    int *best = malloc((size_t)(target + 1) * sizeof(int));
    long long *ways = calloc((size_t)(target + 1), sizeof(long long));

    if (coins == NULL || best == NULL || ways == NULL)
    {
        free(coins);
        free(best);
        free(ways);
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &coins[i]);

    for (int s = 0; s <= target; s++)
        best[s] = INF;

    best[0] = 0;
    ways[0] = 1;

    for (int i = 0; i < n; i++)
    {
        int coin = coins[i];
        for (int s = coin; s <= target; s++)
        {
            if (best[s - coin] != INF &&
                best[s - coin] + 1 < best[s])
                best[s] = best[s - coin] + 1;
        }

        for (int s = coin; s <= target; s++)
        {
            ways[s] = (ways[s] + ways[s - coin]) % MOD;
        }
    }

    if (best[target] == INF)
        printf("-1 0\n");
    else
        printf("%d %lld\n", best[target], ways[target]);

    free(coins);
    free(best);
    free(ways);
    return 0;
}
