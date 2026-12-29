#include <stdio.h>

int main()
{
    int n, m;
    int a[200], b[200];

    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for (int j = 0; j < m; j++)
        scanf("%d", &b[j]);

    int i = 0, j = 0, first = 1;

    while (i < n || j < m)
    {
        int value;

        if (i < n && (j >= m || a[i] <= b[j]))
            value = a[i++];
        else
            value = b[j++];

        if (value >= 0)
        {
            if (!first)
                printf(" ");

            printf("%d", value);
            first = 0;
        }
    }

    if (first)
        printf("[]");

    return 0;
}