#include <stdio.h>
int main()
{
    int a[200], b[200], c[400];
    int n, m, i, j, k = 0;
    scanf("%d %d", &n, &m);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for(i = 0; i < m; i++)
        scanf("%d", &b[i]);
    i = 0;
    j = 0;
    while(i < n && j < m)
    {
        if(a[i] < b[j])
        {
            if(a[i] >= 0)
                c[k++] = a[i];
            i++;
        }
        else
        {
            if(b[j] >= 0)
                c[k++] = b[j];
            j++;
        }
    }
    while(i < n)
    {
        if(a[i] >= 0)
            c[k++] = a[i];
        i++;
    }
    while(j < m)
    {
        if(b[j] >= 0)
            c[k++] = b[j];
        j++;
    }
    if(k == 0)
        printf("[]");
    else
    {
        for(i = 0; i < k; i++)
        {
            printf("%d", c[i]);
            if(i < k - 1)
                printf(" ");
        }
    }
    return 0;
}