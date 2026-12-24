#include <stdio.h>
int main()
{
    int n, t, i, j;
    int a[15];
    int p[10005], ways[10005];
    scanf("%d %d", &n, &t);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for(i = 0; i <= t; i++)
    {
        p[i] = 999999;
        ways[i] = 0;
    }
    p[0] = 0;
    ways[0] = 1;
    for(i = 0; i < n; i++)
    {
        for(j = a[i]; j <= t; j++)
        {
            if(p[j-a[i]] + 1 < p[j])
                p[j] = p[j-a[i]] + 1;
            ways[j] = (ways[j] + ways[j-a[i]]) % 1000000007;
        }
    }
    if(p[t] == 999999)
        printf("-1 0");
    else
        printf("%d %d", p[t], ways[t]);
    return 0;
}