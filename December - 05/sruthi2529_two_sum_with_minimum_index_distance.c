#include <stdio.h>
int main()
{
    int n, t, d, i, j;
    int a[100000];
    scanf("%d %d %d", &n, &t, &d);
    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }
    for(j = 0; j < n; j++)
    {
        for(i = 0; i < j; i++)
        {
            if(j - i >= d && a[i] + a[j] == t)
            {
                printf("%d %d", i, j);
                return 0;
            }
        }
    }
    printf("-1 -1");
    return 0;
}
