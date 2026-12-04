#include <stdio.h>
#include <limits.h>

int main(void)
{
    int m, n;
    scanf("%d %d", &m, &n);

    int a[1000], b[1000];
    for (int i = 0; i < m; i++) scanf("%d", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);

    if (m > n)
    {
        int *tmp = a; (void)tmp;
        /* Use the shorter array as the binary-search array by swapping copies. */
        int c[1000];
        for (int i = 0; i < m; i++) c[i] = a[i];
        for (int i = 0; i < n; i++) a[i] = b[i];
        for (int i = 0; i < m; i++) b[i] = c[i];
        int t = m; m = n; n = t;
    }

    int low = 0, high = m;
    double median = 0.0;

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
            if ((m + n) % 2)
                median = (leftA > leftB) ? leftA : leftB;
            else
            {
                int x = (leftA > leftB) ? leftA : leftB;
                int y = (rightA < rightB) ? rightA : rightB;
                median = ((double)x + (double)y) / 2.0;
            }
            break;
        }
        else if (leftA > rightB)
            high = i - 1;
        else
            low = i + 1;
    }

    printf("%.5f\n", median);
    return 0;
}
