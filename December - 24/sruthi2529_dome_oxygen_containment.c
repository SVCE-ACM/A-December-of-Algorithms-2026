#include <stdio.h>
int m, n;
int a[200][200], visited[200][200];
int hx[40001], hy[40001], hh[40001];
int size = 0;
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
void push(int x, int y, int h)
{
    int i = ++size;
    while(i > 1 && hh[i / 2] > h)
    {
        hx[i] = hx[i / 2];
        hy[i] = hy[i / 2];
        hh[i] = hh[i / 2];
        i = i / 2;
    }
    hx[i] = x;
    hy[i] = y;
    hh[i] = h;
}
void pop(int *x, int *y, int *h)
{
    int i = 1, j;
    int tx = hx[size];
    int ty = hy[size];
    int th = hh[size];
    *x = hx[1];
    *y = hy[1];
    *h = hh[1];
    size--;
    while(i * 2 <= size)
    {
        j = i * 2;
        if(j + 1 <= size && hh[j + 1] < hh[j])
            j++;
        if(th <= hh[j])
            break;
        hx[i] = hx[j];
        hy[i] = hy[j];
        hh[i] = hh[j];
        i = j;
    }
    hx[i] = tx;
    hy[i] = ty;
    hh[i] = th;
}
int main()
{
    int i, j, x, y, h, nx, ny;
    long long water = 0;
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
            if(i == 0 || j == 0 || i == m - 1 || j == n - 1)
            {
                if(visited[i][j] == 0)
                {
                    push(i, j, a[i][j]);
                    visited[i][j] = 1;
                }
            }
        }
    }
    while(size > 0)
    {
        pop(&x, &y, &h);
        for(i = 0; i < 4; i++)
        {
            nx = x + dx[i];
            ny = y + dy[i];
            if(nx >= 0 && nx < m && ny >= 0 && ny < n)
            {
                if(visited[nx][ny] == 0)
                {
                    visited[nx][ny] = 1;
                    if(a[nx][ny] < h)
                        water = water + h - a[nx][ny];
                    if(a[nx][ny] > h)
                        push(nx, ny, a[nx][ny]);
                    else
                        push(nx, ny, h);
                }
            }
        }
    }
    printf("%lld", water);
    return 0;
}
