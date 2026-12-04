#include <stdio.h>

int main(void)
{
    int n, m;
    scanf("%d %d", &n, &m);

    int order[100];
    int isFriend[101] = {0};

    for (int i = 0; i < n; i++)
        scanf("%d", &order[i]);

    for (int i = 0; i < m; i++)
    {
        int id;
        scanf("%d", &id);
        isFriend[id] = 1;
    }

    int first = 1;
    for (int i = 0; i < n; i++)
    {
        if (isFriend[order[i]])
        {
            if (!first) printf(" ");
            printf("%d", order[i]);
            first = 0;
        }
    }
    printf("\n");

    return 0;
}
