#include <stdio.h>
#include <stdlib.h>

typedef struct { long long l, r; } Interval;

int cmp(const void *a, const void *b)
{
    const Interval *x = a, *y = b;
    if (x->l < y->l) return -1;
    if (x->l > y->l) return 1;
    if (x->r < y->r) return -1;
    if (x->r > y->r) return 1;
    return 0;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    Interval *a = malloc((size_t)n * sizeof(Interval));
    if (!a) return 1;

    for (int i = 0; i < n; i++)
        scanf("%lld %lld", &a[i].l, &a[i].r);

    qsort(a, n, sizeof(Interval), cmp);

    int windows = 0;
    long long total = 0, left = 0, right = -1;

    for (int i = 0; i < n; i++)
    {
        if (windows == 0 || a[i].l > right)
        {
            if (windows > 0) total += right - left + 1;
            left = a[i].l;
            right = a[i].r;
            windows++;
        }
        else if (a[i].r > right)
        {
            right = a[i].r;
        }
    }

    if (windows > 0) total += right - left + 1;
    printf("%d %lld\n", windows, total);
    free(a);
    return 0;
}
