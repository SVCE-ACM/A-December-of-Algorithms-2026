
#include <stdio.h>
#include <stdlib.h>

int cmpLL(const void *a, const void *b)
{
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;

    return (x > y) - (x < y);
}

int lowerBound(long long arr[], int n, long long value)
{
    int low = 0, high = n;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] < value)
            low = mid + 1;
        else
            high = mid;
    }

    return low;
}

void update(int bit[], int n, int index, int value)
{
    for (int i = index + 1; i <= n; i += i & -i)
        bit[i] += value;
}

int findKth(int bit[], int n, int k)
{
    int index = 0;
    int mask = 1;

    while (mask * 2 <= n)
        mask *= 2;

    for (; mask > 0; mask /= 2)
    {
        int next = index + mask;

        if (next <= n && bit[next] < k)
        {
            index = next;
            k -= bit[next];
        }
    }

    return index;
}

int main(void)
{
    int n, k;
    scanf("%d %d", &n, &k);

    long long *a = malloc((size_t)n * sizeof(long long));
    long long *sorted = malloc((size_t)n * sizeof(long long));
    int *bit = calloc((size_t)n + 1, sizeof(int));

    if (!a || !sorted || !bit)
        return 1;

    for (int i = 0; i < n; i++)
    {
        scanf("%lld", &a[i]);
        sorted[i] = a[i];
    }

    // Coordinate compression
    qsort(sorted, n, sizeof(long long), cmpLL);

    int unique = 0;

    for (int i = 0; i < n; i++)
    {
        if (i == 0 || sorted[i] != sorted[i - 1])
            sorted[unique++] = sorted[i];
    }

    // Insert the first window
    for (int i = 0; i < k; i++)
    {
        int pos = lowerBound(sorted, unique, a[i]);
        update(bit, unique, pos, 1);
    }

    // Lower median: 1-based rank
    int medianOrder = (k + 1) / 2;

    int pos = findKth(bit, unique, medianOrder);

    long long bestValue = sorted[pos];
    int bestStart = 0;

    // Slide the window
    for (int start = 1; start + k <= n; start++)
    {
        // Remove outgoing element
        int oldPos = lowerBound(sorted, unique, a[start - 1]);
        update(bit, unique, oldPos, -1);

        // Insert incoming element
        int newPos = lowerBound(sorted, unique, a[start + k - 1]);
        update(bit, unique, newPos, 1);

        // Find lower median
        pos = findKth(bit, unique, medianOrder);

        if (sorted[pos] > bestValue)
        {
            bestValue = sorted[pos];
            bestStart = start;
        }
    }

    printf("%lld %d\n", bestValue, bestStart);

    free(a);
    free(sorted);
    free(bit);

    return 0;
}

