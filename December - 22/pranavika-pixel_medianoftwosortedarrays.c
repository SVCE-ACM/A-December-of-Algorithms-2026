#include <stdio.h>
#include <limits.h>

int main()
{
    int m, n;
    int a[2000], b[2000];

    scanf("%d %d", &m, &n);

    for (int i = 0; i < m; i++)
        scanf("%d", &a[i]);

    for (int i = 0; i < n; i++)
        scanf("%d", &b[i]);

    if (m > n)
    {
        int temp[2000];

        for (int i = 0; i < n; i++)
            temp[i] = b[i];

        for (int i = 0; i < m; i++)
            b[i] = a[i];

        for (int i = 0; i < n; i++)
            a[i] = temp[i];

        int t = m;
        m = n;
        n = t;
    }

    int low = 0, high = m;

    while (low <= high)
    {
        int i = (low + high) / 2;
        int j = (m + n + 1) / 2 - i;

        int leftA = (i == 0) ? INT_MIN : a[i - 1];
        int rightA = (i == m) ? INT_MAX : a[i];

        int leftB = (j == 0) ? INT_MIN : b[j - 1];
        int rightB = (j == n) ? INT_MAX : b[j];

        if (leftA <= rightB && leftB <= rightA)
        {
            if ((m + n) % 2 == 1)
                printf("%.5f", (double)(leftA > leftB ? leftA : leftB));
            else
            {
                int x = leftA > leftB ? leftA : leftB;
                int y = rightA < rightB ? rightA : rightB;

                printf("%.5f", ((double)x + y) / 2.0);
            }

            return 0;
        }
        else if (leftA > rightB)
            high = i - 1;
        else
            low = i + 1;
    }

    return 0;
}