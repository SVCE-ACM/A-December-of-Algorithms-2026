#include <stdio.h>
int main() 
{
    int n, a[1000], key, i, j;
    long count = 0;
    scanf("%d", &n);
    for (i = 0; i < n; i++) 
        scanf("%d", &a[i]);
    scanf("%d", &key);
    for (i = 0; i < n; i++)
        for (j = i + 2; j < n; j++)
            if (a[i] + a[j] == key)
                count++;
    printf("%ld\n", count);
    return 0;
}
