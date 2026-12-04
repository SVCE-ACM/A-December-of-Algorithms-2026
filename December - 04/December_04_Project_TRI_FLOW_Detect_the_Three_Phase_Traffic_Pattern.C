#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    scanf("%d", &n);

    int *a = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    int i = 0;

    // Phase 1: strictly increasing
    int start = i;
    while (i + 1 < n && a[i] < a[i + 1]) i++;
    int ok = (i > start);

    // Phase 2: strictly decreasing
    start = i;
    while (i + 1 < n && a[i] > a[i + 1]) i++;
    ok = ok && (i > start);

    // Phase 3: strictly increasing
    start = i;
    while (i + 1 < n && a[i] < a[i + 1]) i++;
    ok = ok && (i > start);

    // Must have consumed the whole array
    ok = ok && (i == n - 1);

    printf(ok ? "true\n" : "false\n");

    free(a);
    return 0;
}