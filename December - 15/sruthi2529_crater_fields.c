#include <stdio.h>
int a[300][300], visit[300][300];
int stack[90000];
int m, n;
int count(int i, int j)
{
    int top = -1;
    int x, y, k;
    int area = 0;
    stack[++top] = i * n + j;
    visit[i][j] = 1;
    while(top >= 0)
    {
        k = stack[top--];
        x = k / n;
        y = k % n;
        area++;
        if(x + 1 < m && a[x+1][y] == 1
           && visit[x+1][y] == 0)
        {
            visit[x+1][y] = 1;
            stack[++top] = (x+1) * n + y;
        }
        if(x - 1 >= 0 && a[x-1][y] == 1
           && visit[x-1][y] == 0)
        {
            visit[x-1][y] = 1;
            stack[++top] = (x-1) * n + y;
        }
        if(y + 1 < n && a[x][y+1] == 1
           && visit[x][y+1] == 0)
        {
            visit[x][y+1] = 1;
            stack[++top] = x * n + (y+1);
        }
        if(y - 1 >= 0 && a[x][y-1] == 1
           && visit[x][y-1] == 0)
        {
            visit[x][y-1] = 1;
            stack[++top] = x * n + (y-1);
        }
    }
    return area;
}
int main()
{
    int i, j, area;
    int field = 0, max = 0;
    scanf("%d %d", &m, &n);
    for(i = 0; i < m; i++)
    {
        for(j = 0; j < n; j++)
            scanf("%d", &a[i][j]);
    }
    for(i = 0; i < m; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(a[i][j] == 1 && visit[i][j] == 0)
            {
                area = count(i, j);
                field++;
                if(area > max)
                    max = area;
            }
        }
    }
    printf("%d %d", field, max);
    return 0;
}