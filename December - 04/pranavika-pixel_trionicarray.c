#include <stdio.h>

int main()
{
    int n, a[100000], i = 0;

    scanf("%d", &n);

    for (int j = 0; j < n; j++)
        scanf("%d", &a[j]);

    while (i < n - 1 && a[i] < a[i + 1])
        i++;

    if (i == 0 || i == n - 1)
    {
        printf("false");
        return 0;
    }

    int p = i;

    while (i < n - 1 && a[i] > a[i + 1])
        i++;

    if (i == p || i == n - 1)
    {
        printf("false");
        return 0;
    }

    int q = i;

    while (i < n - 1 && a[i] < a[i + 1])
        i++;

    if (i == q || i != n - 1)
        printf("false");
    else
        printf("true");

    return 0;
}