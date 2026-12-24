#include <stdio.h>
int main()
{
    int m, n, i, j, low, high, half;
    int l1, l2, r1, r2;
    int a[1000], b[1000];
    scanf("%d %d", &m, &n);
    for(i = 0; i < m; i++)
        scanf("%d", &a[i]);
    for(i = 0; i < n; i++)
        scanf("%d", &b[i]);
    half = (m + n + 1) / 2;
    low = 0;
    high = m;
    if(half > n)
        low = half - n;
    if(half < m)
        high = half;
    while(low <= high)
    {
        i = (low + high) / 2;
        j = half - i;
        if(i == 0)
            l1 = -1000001;
        else
            l1 = a[i - 1];
        if(j == 0)
            l2 = -1000001;
        else
            l2 = b[j - 1];
        if(i == m)
            r1 = 1000001;
        else
            r1 = a[i];
        if(j == n)
            r2 = 1000001;
        else
            r2 = b[j];
        if(l1 <= r2 && l2 <= r1)
        {
            int left, right;
            if(l1 > l2)
                left = l1;
            else
                left = l2;
            if(r1 < r2)
                right = r1;
            else
                right = r2;
            if((m + n) % 2 == 1)
                printf("%.5f", (double)left);
            else
                printf("%.5f", (left + right) / 2.0);
            break;
        }
        else if(l1 > r2)
            high = i - 1;
        else
            low = i + 1;
    }
    return 0;
}