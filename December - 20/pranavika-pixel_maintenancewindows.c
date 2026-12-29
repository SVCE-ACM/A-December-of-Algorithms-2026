#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    long long start, end;
} Interval;

Interval a[100000];

int compare(const void *x, const void *y)
{
    Interval *p = (Interval *)x;
    Interval *q = (Interval *)y;

    if (p->start < q->start) return -1;
    if (p->start > q->start) return 1;
    return 0;
}

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
        scanf("%lld %lld", &a[i].start, &a[i].end);

    qsort(a, n, sizeof(Interval), compare);

    int count = 0;
    long long total = 0;
    long long left = a[0].start;
    long long right = a[0].end;

    for (int i = 1; i < n; i++)
    {
        if (a[i].start <= right)
        {
            if (a[i].end > right)
                right = a[i].end;
        }
        else
        {
            count++;
            total += right - left + 1;

            left = a[i].start;
            right = a[i].end;
        }
    }

    count++;
    total += right - left + 1;

    printf("%d %lld", count, total);

    return 0;
}