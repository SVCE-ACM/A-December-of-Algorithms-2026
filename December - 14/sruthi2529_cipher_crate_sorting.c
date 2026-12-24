#include <stdio.h>
#include <string.h>
char a[10000][101];
int visit[10000];
int main()
{
    int n, i, j, k;
    int count, group = 0, max = 0;
    scanf("%d", &n);
    for(i = 0; i < n; i++)
        scanf("%100s", a[i]);
    for(i = 0; i < n; i++)
    {
        int len = strlen(a[i]);
        for(j = 0; j < len; j++)
        {
            for(k = j+1; k < len; k++)
            {
                if(a[i][j] > a[i][k])
                {
                    char t = a[i][j];
                    a[i][j] = a[i][k];
                    a[i][k] = t;
                }
            }
        }
    }
    for(i = 0; i < n; i++)
    {
        if(visit[i] == 1)
            continue;
        count = 0;
        group++;
        for(j = i; j < n; j++)
        {
            if(visit[j] == 0 && strcmp(a[i], a[j]) == 0)
            {
                count++;
                visit[j] = 1;
            }
        }
        if(count > max)
            max = count;
    }
    printf("%d %d", group, max);
    return 0;
}