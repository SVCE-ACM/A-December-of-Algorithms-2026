#include <stdio.h>

int main()
{
    int n, m, k;
    int a[100000], b[100000];

    scanf("%d %d %d", &n, &m, &k);

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    for (int j = 0; j < m; j++)
    {
        scanf("%d", &b[j]);
    }

    int i = 0, j = 0;
    int count = 0, answer = 0;

    while (count < k)
    {
        if (i < n && (j >= m || a[i] <= b[j]))
        {
            answer = a[i];
            i++;
        }
        else
        {
            answer = b[j];
            j++;
        }

        count++;
    }

    printf("%d\n", answer);

    return 0;
}