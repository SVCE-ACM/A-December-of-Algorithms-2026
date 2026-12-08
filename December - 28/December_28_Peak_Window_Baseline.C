#include <stdio.h>
#include <stdlib.h>

int cmpLL(const void *a, const void *b)
{
    long long x = *(const long long *)a, y = *(const long long *)b;
    return (x > y) - (x < y);
}

int main(void)
{
    int n, k;
    scanf("%d %d", &n, &k);

    long long *a = malloc((size_t)n * sizeof(long long));
    long long *sorted = malloc((size_t)n * sizeof(long long));
    int *bit = calloc((size_t)n + 1, sizeof(int));
    if (!a || !sorted || !bit) return 1;

    for (int i = 0; i < n; i++) scanf("%lld", &a[i]), sorted[i] = a[i];
    qsort(sorted, n, sizeof(long long), cmpLL);

    int unique = 0;
    for (int i = 0; i < n; i++)
        if (i == 0 || sorted[i] != sorted[i - 1])
            sorted[unique++] = sorted[i];

    #define ADD(idx, delta) do { for (int z = (idx) + 1; z <= unique; z += z & -z) bit[z] += (delta); } while (0)
    #define KTH(order, result) do { \
        int idx = 0, mask = 1; \
        while ((mask << 1) <= unique) mask <<= 1; \
        for (; mask; mask >>= 1) { int next = idx + mask; if (next <= unique && bit[next] < (order)) { idx = next; (order) -= bit[next]; } } \
        (result) = idx; \
    } while (0)

    for (int i = 0; i < k; i++)
    {
        int lo = 0, hi = unique;
        while (lo < hi) { int mid = (lo + hi) / 2; if (sorted[mid] < a[i]) lo = mid + 1; else hi = mid; }
        ADD(lo, 1);
    }

    int medianOrder = (k + 1) / 2;
    int rank = medianOrder, idx = 0;
    KTH(rank, idx);
    long long bestValue = sorted[idx];
    int bestStart = 0;

    for (int start = 1; start + k <= n; start++)
    {
        int oldLo = 0, oldHi = unique;
        while (oldLo < oldHi) { int mid = (oldLo + oldHi) / 2; if (sorted[mid] < a[start - 1]) oldLo = mid + 1; else oldHi = mid; }
        ADD(oldLo, -1);

        int newLo = 0, newHi = unique;
        while (newLo < newHi) { int mid = (newLo + newHi) / 2; if (sorted[mid] < a[start + k - 1]) newLo = mid + 1; else newHi = mid; }
        ADD(newLo, 1);

        rank = medianOrder;
        KTH(rank, idx);
        if (sorted[idx] > bestValue)
        {
            bestValue = sorted[idx];
            bestStart = start;
        }
    }

    printf("%lld %d\n", bestValue, bestStart);
    free(a); free(sorted); free(bit);
    return 0;
}
