#include <stdio.h>
int a[300][300];
int r[90000], c[90000];
int main()
{
    int m, n, i, j;
    int front = 0, rear = 0;
    int h = 0, t = 0;
    scanf("%d %d", &m, &n);
    for(i = 0; i < m; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &a[i][j]);
            if(a[i][j] == 2)
            {
                r[rear] = i;
                c[rear] = j;
                rear++;
            }
            if(a[i][j] == 1)
                h++;
        }
    }
    while(front < rear && h > 0)
    {
        int size = rear - front;
        int change = 0;
        for(i = 0; i < size; i++)
        {
            int x = r[front];
            int y = c[front];
            front++;
            if(x > 0 && a[x-1][y] == 1)
            {
                a[x-1][y] = 2;
                r[rear] = x-1;
                c[rear++] = y;
                h--;
                change = 1;
            }
            if(x < m-1 && a[x+1][y] == 1)
            {
                a[x+1][y] = 2;
                r[rear] = x+1;
                c[rear++] = y;
                h--;
                change = 1;
            }
            if(y > 0 && a[x][y-1] == 1)
            {
                a[x][y-1] = 2;
                r[rear] = x;
                c[rear++] = y-1;
                h--;
                change = 1;
            }
            if(y < n-1 && a[x][y+1] == 1)
            {
                a[x][y+1] = 2;
                r[rear] = x;
                c[rear++] = y+1;
                h--;
                change = 1;
            }
        }
        if(change)
            t++;
    }
    if(h > 0)
        printf("-1");
    else
        printf("%d", t);
    return 0;
}