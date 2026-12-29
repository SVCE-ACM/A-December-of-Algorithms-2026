#include <stdio.h>

int main()
{
    int n, m;
    int a[100000], friends[8];

    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for (int i = 0; i < m; i++)
        scanf("%d", &friends[i]);

    int first = 1;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (a[i] == friends[j])
            {
                if (!first)
                    printf(" ");

                printf("%d", a[i]);
                first = 0;
                break;
            }
        }
    }

    return 0;
}