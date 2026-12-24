#include <stdio.h>
int a[200000];
int prefix[200001];
int n, k;
int check(int x)
{
    int i;
    prefix[0] = 0;
    for(i = 0; i < n; i++)
    {
        if(a[i] >= x)
            prefix[i + 1] = prefix[i] + 1;
        else
            prefix[i + 1] = prefix[i] - 1;
    }
    for(i = 0; i <= n - k; i++)
    {
        if(prefix[i + k] - prefix[i] > 0)
            return i;
    }
    return -1;
}
int main()
{
    int i, low, high, mid, result;
    scanf("%d %d", &n, &k);
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);
    low = -1000000000;
    high = 1000000000;
    while(low < high)
    {
        mid = low + (high - low + 1) / 2;
        if(check(mid) != -1)
            low = mid;
        else
            high = mid - 1;
    }
    result = check(low);
    printf("%d %d", low, result);
    return 0;
}