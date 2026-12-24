#include <stdio.h>
int main()
{
    int n, i, j, k, temp;
    int a[3000];
    int count = 0;
    scanf("%d", &n);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    for(i = 0; i < n-1; i++)
    {
        for(j = 0; j < n-i-1; j++)
        {
            if(a[j] > a[j+1])
            {
                temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;
            }
        }
    }
    for(i = 0; i < n-2; i++)
    {
        if(i > 0 && a[i] == a[i-1])
            continue;
        j = i + 1;
        k = n - 1;
        while(j < k)
        {
            if(a[i] + a[j] + a[k] == 0)
            {
                count++;
                while(j < k && a[j] == a[j+1])
                    j++;
                while(j < k && a[k] == a[k-1])
                    k--;
                j++;
                k--;
            }
            else if(a[i] + a[j] + a[k] < 0)
                j++;
            else
                k--;
        }
    }
    printf("%d", count);
    return 0;
}
