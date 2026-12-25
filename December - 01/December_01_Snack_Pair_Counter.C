
#include <stdio.h>

int main(void)
{
    int n, target, count = 0;
    int points[1000];

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &points[i]);
    }

    scanf("%d", &target);

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 2; j < n; j++)
        {
            if (points[i] + points[j] == target)
            {
                count++;
            }
        }
    }

    printf("%d\n", count);

    return 0;
}
