#include <stdio.h>
int a[100000];
int main()
{
    int n, i = 0, first = 0, second = 0, third = 0;
    scanf("%d", &n);
    for (int j = 0; j < n; j++)
        scanf("%d", &a[j]);
    while (i + 1 < n && a[i] < a[i+1])
    {
        i++;
        first = 1;
    }
    while (i + 1 < n && a[i] > a[i+1])
    {
        i++;
        second = 1;
    }
    while (i + 1 < n && a[i] < a[i+1])
    {
        i++;
        third = 1;
    }
    printf("%s\n", (first && second && third && i == n-1) ? "true" : "false");
    return 0;
}