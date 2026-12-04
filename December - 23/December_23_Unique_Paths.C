#include <stdio.h>

int m, n, totalEmpty = 0, endPos = -1;
int grid[20][20];
long long dfs(int r, int c, int visited)
{
    if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == -1)
        return 0;

    int pos = r * n + c;
    int bit = 1 << pos;
    if (visited & bit) return 0;

    if (grid[r][c] == 2)
        return (__builtin_popcount((unsigned int)(visited | bit)) == totalEmpty) ? 1 : 0;

    visited |= bit;
    return dfs(r - 1, c, visited) +
           dfs(r + 1, c, visited) +
           dfs(r, c - 1, visited) +
           dfs(r, c + 1, visited);
}

int main(void)
{
    scanf("%d %d", &m, &n);
    int sr = 0, sc = 0;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &grid[i][j]);
            if (grid[i][j] != -1) totalEmpty++;
            if (grid[i][j] == 1) { sr = i; sc = j; }
        }

    printf("%lld\n", dfs(sr, sc, 0));
    return 0;
}
