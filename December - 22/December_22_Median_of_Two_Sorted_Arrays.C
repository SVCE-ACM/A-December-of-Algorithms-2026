
#include <stdio.h>
#include <limits.h>

int main(void)
{
    int m, n;
    scanf("%d %d", &m, &n);

    int a[1000], b[1000];

    for (int i = 0; i < m; i++)
        scanf("%d", &a[i]);

    for (int i = 0; i < n; i++)
        scanf("%d", &b[i]);

    // Use the shorter array for binary search
    int *A = a;
    int *B = b;

    int sizeA = m;
    int sizeB = n;

    if (sizeA > sizeB)
    {
        int *temp = A;
        A = B;
        B = temp;

        int t = sizeA;
        sizeA = sizeB;
        sizeB = t;
    }

    int low = 0, high = sizeA;
    double median = 0.0;

    while (low <= high)
    {
        int i = (low + high) / 2;
        int j = (sizeA + sizeB + 1) / 2 - i;

        int leftA = (i == 0) ? INT_MIN : A[i - 1];
        int rightA = (i == sizeA) ? INT_MAX : A[i];

        int leftB = (j == 0) ? INT_MIN : B[j - 1];
        int rightB = (j == sizeB) ? INT_MAX : B[j];

        if (leftA <= rightB && leftB <= rightA)
        {
            if ((sizeA + sizeB) % 2)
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
```
