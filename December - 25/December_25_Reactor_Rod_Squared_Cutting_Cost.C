#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int compareInt(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void)
{
    int L, m;
    scanf("%d %d", &L, &m);

    int points[102];
    points[0] = 0;
    for (int i = 1; i <= m; i++) scanf("%d", &points[i]);
    points[m + 1] = L;

    if (m > 1)
        qsort(points + 1, (size_t)m, sizeof(int), compareInt);

    long long dp[102][102] = {{0}};

    for (int gap = 2; gap <= m + 1; gap++)
        for (int i = 0; i + gap <= m + 1; i++)
        {
            int j = i + gap;
            dp[i][j] = LLONG_MAX;
            long long len = points[j] - points[i];
            for (int k = i + 1; k < j; k++)
            {
                long long cost = dp[i][k] + dp[k][j] + len * len;
                if (cost < dp[i][j]) dp[i][j] = cost;
            }
            if (j == i + 1) dp[i][j] = 0;
        }

    printf("%lld\n", dp[0][m + 1]);
    return 0;
}
