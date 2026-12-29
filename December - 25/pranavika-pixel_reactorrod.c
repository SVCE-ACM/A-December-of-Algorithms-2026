#include <stdio.h>
#include <stdlib.h>

long long dp[105][105];
int pos[105];

int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int main()
{
    int L, m;

    scanf("%d %d", &L, &m);

    pos[0] = 0;

    for (int i = 1; i <= m; i++)
        scanf("%d", &pos[i]);

    pos[m + 1] = L;

    qsort(pos, m + 2, sizeof(int), compare);

    for (int gap = 2; gap <= m + 1; gap++)
    {
        for (int i = 0; i + gap <= m + 1; i++)
        {
            int j = i + gap;
            dp[i][j] = 1000000000000000LL;

            for (int k = i + 1; k < j; k++)
            {
                long long length = pos[j] - pos[i];

                long long cost = dp[i][k] +
                                 dp[k][j] +
                                 length * length;

                if (cost < dp[i][j])
                    dp[i][j] = cost;
            }
        }
    }

    printf("%lld\n", dp[0][m + 1]);

    return 0;
}