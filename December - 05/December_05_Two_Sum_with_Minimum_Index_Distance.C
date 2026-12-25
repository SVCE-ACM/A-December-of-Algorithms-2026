#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long v;
    int idx;
} Pair;

int cmp(const void *x, const void *y) {
    const Pair *p = (const Pair *)x;
    const Pair *q = (const Pair *)y;
    if (p->v != q->v) return (p->v < q->v) ? -1 : 1;
    return p->idx - q->idx;
}

int main(void) {
    int n, d;
    long long t;
    scanf("%d %lld %d", &n, &t, &d);

    long long *a = (long long *)malloc(n * sizeof(long long));
    Pair *p = (Pair *)malloc(n * sizeof(Pair));

    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
        p[i].v = a[i];
        p[i].idx = i;
    }

    qsort(p, n, sizeof(Pair), cmp);

    for (int j = d; j < n; j++) {
        long long need = t - a[j];

        // Lower bound: first pair with value >= need
        int lo = 0, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (p[mid].v < need) lo = mid + 1;
            else hi = mid;
        }

        if (lo < n && p[lo].v == need && p[lo].idx <= j - d) {
            printf("%d %d\n", p[lo].idx, j);
            free(a);
            free(p);
            return 0;
        }
    }

    printf("-1 -1\n");
    free(a);
    free(p);
    return 0;
}