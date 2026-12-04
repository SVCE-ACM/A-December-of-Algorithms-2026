#include <stdio.h>
#include <stdlib.h>

int compareInt(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void)
{
    int n;
    scanf("%d", &n);

    int *a = malloc((size_t)n * sizeof(int));
    if (a == NULL) return 1;

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    qsort(a, n, sizeof(int), compareInt);

    long long count = 0;

    for (int i = 0; i < n - 2; i++)
    {
        if (i > 0 && a[i] == a[i - 1])
            continue;

        int left = i + 1;
        int right = n - 1;

        while (left < right)
        {
            long long sum = (long long)a[i] + a[left] + a[right];

            if (sum < 0)
                left++;
            else if (sum > 0)
                right--;
            else
            {
                count++;

                int lv = a[left];
                int rv = a[right];

                while (left < right && a[left] == lv) left++;
                while (left < right && a[right] == rv) right--;
            }
        }
    }

    printf("%lld\n", count);
    free(a);
    return 0;
}
