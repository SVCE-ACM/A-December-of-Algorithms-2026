#include <stdio.h>

int m, n;
int grid[20][20];

long long dfs(int r, int c, int remain)
{
    if (r < 0 || r >= m || c < 0 || c >= n)
        return 0;

    if (grid[r][c] == -1)
        return 0;

    if (grid[r][c] == 2)
        return (remain == 1) ? 1 : 0;

    int old = grid[r][c];
    grid[r][c] = -1;

    long long ways = 0;

    ways += dfs(r + 1, c, remain - 1);
    ways += dfs(r - 1, c, remain - 1);
    ways += dfs(r, c + 1, remain - 1);
    ways += dfs(r, c - 1, remain - 1);

    grid[r][c] = old;

    return ways;
}

int main()
{
    int sr = 0, sc = 0, remain = 0;

    scanf("%d %d", &m, &n);

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &grid[i][j]);

            if (grid[i][j] != -1)
                remain++;

            if (grid[i][j] == 1)
            {
                sr = i;
                sc = j;
            }
        }
    }

    printf("%lld\n", dfs(sr, sc, remain));

    return 0;
}