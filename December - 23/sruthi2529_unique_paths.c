#include <stdio.h>
int m, n;
int grid[20][20];
int visit[20][20];
int total = 0;
int count = 0;
int paths = 0;
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
void solve(int x, int y)
{
    int i;
    visit[x][y] = 1;
    count++;
    if(grid[x][y] == 2)
    {
        if(count == total)
            paths++;
    }
    else
    {
        for(i = 0; i < 4; i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx >= 0 && nx < m && ny >= 0 && ny < n)
            {
                if(grid[nx][ny] != -1 && visit[nx][ny] == 0)
                    solve(nx, ny);
            }
        }
    }
    visit[x][y] = 0;
    count--;
}
int main()
{
    int i, j, sx = 0, sy = 0;
    scanf("%d %d", &m, &n);
    for(i = 0; i < m; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &grid[i][j]);
            if(grid[i][j] != -1)
                total++;
            if(grid[i][j] == 1)
            {
                sx = i;
                sy = j;
            }
        }
    }
    solve(sx, sy);
    printf("%d", paths);
    return 0;
}
