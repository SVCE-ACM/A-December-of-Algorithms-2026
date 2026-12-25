#include <stdio.h>
#include <stdlib.h>

#define NEG_INF (-1LL)
#define POS_INF (2000000000LL)

long long kthElement(int *a, int n, int *b, int m, int k) {
    // Make sure a[] is the smaller array
    if (n > m) {
        int *tp = a; a = b; b = tp;
        int tn = n; n = m; m = tn;
    }

    int lo = (k - m > 0) ? k - m : 0;
    int hi = (k < n) ? k : n;

    while (lo <= hi) {
        int i = lo + (hi - lo) / 2;
        int j = k - i;

        long long aLeft  = (i > 0) ? a[i - 1] : NEG_INF;
        long long aRight = (i < n) ? a[i]     : POS_INF;
        long long bLeft  = (j > 0) ? b[j - 1] : NEG_INF;
        long long bRight = (j < m) ? b[j]     : POS_INF;

        if (aLeft <= bRight && bLeft <= aRight) {
            return aLeft > bLeft ? aLeft : bLeft;
        } else if (aLeft > bRight) {
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }
    return -1; // unreachable for valid input
}

int main(void) {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    int *a = (int *)malloc(n * sizeof(int));
    int *b = (int *)malloc(m * sizeof(int));

    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    for (int i = 0; i < m; i++) scanf("%d", &b[i]);

    printf("%lld\n", kthElement(a, n, b, m, k));

    free(a);
    free(b);
    return 0;
}