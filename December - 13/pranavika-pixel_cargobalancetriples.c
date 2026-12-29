#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int main()
{
    int n, a[3000];
    long long count = 0;

    scanf("%d", &n);

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    qsort(a, n, sizeof(int), compare);

    for (int i = 0; i < n - 2; i++)
    {
        if (i > 0 && a[i] == a[i - 1])
            continue;

        int left = i + 1;
        int right = n - 1;

        while (left < right)
        {
            long long sum = (long long)a[i] + a[left] + a[right];

            if (sum == 0)
            {
                count++;

                int x = a[left];
                int y = a[right];

                while (left < right && a[left] == x)
                    left++;

                while (left < right && a[right] == y)
                    right--;
            }
            else if (sum < 0)
                left++;
            else
                right--;
        }
    }

    printf("%lld", count);

    return 0;
}