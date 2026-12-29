#include <stdio.h>

int main()
{
    int n, x;
    long long sum = 0;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &x);

        sum += x;

        printf("%lld", sum);

        if (i < n - 1)
            printf(" ");
    }

    return 0;
}