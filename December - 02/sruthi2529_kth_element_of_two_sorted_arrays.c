#include <stdio.h>
int main()
{
    int a[100000], b[100000], n, m, k, i = 0, j = 0, count = 0, value;
    scanf("%d %d %d", &n, &m, &k);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for(j = 0; j < m; j++)
        scanf("%d", &b[j]);
        i=0;
        j=0;
    while(i < n && j < m)
    {
        if(a[i] < b[j])
        {
            value = a[i];
            i++;
        }
        else
        {
            value = b[j];
            j++;
        }
        count++;
        if(count == k)
        {
            printf("%d", value);
            return 0;
        }
    }
    while(i < n)
    {
        value = a[i];
        i++;
        count++;
        if(count == k)
        {
            printf("%d", value);
            return 0;
        }
    }
    while(j < m)
    {
        value = b[j];
        j++;
        count++;
        if(count == k)
        {
            printf("%d", value);
            return 0;
        }
    }
    return 0;
}

