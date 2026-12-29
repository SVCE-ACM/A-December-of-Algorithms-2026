
#include <stdio.h>
#include <stdlib.h>

#define MAX 200005

int a[MAX], sorted[MAX], bit[MAX];
int rankValue[MAX];

int compare(const void *x, const void *y)
{
    int a = *(int *)x;
    int b = *(int *)y;

    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void update(int i, int value, int n)
{
    while (i <= n) {
        bit[i] += value;
        i += i & -i;
    }
}

int kth(int k, int n)
{
    int index = 0;

    int step = 1;
    while (step * 2 <= n)
        step *= 2;

    for (; step > 0; step /= 2) {
        int next = index + step;

        if (next <= n && bit[next] < k) {
            index = next;
            k -= bit[next];
        }
    }

    return index + 1;
}

int main()
{
    int n, k;
    scanf("%d %d", &n, &k);

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        sorted[i] = a[i];
    }

    qsort(sorted, n, sizeof(int), compare);

    int unique = 0;

    for (int i = 0; i < n; i++) {
        if (i == 0 || sorted[i] != sorted[i - 1])
            sorted[unique++] = sorted[i];
    }

    for (int i = 0; i < n; i++) {
        int low = 0, high = unique - 1;

        while (low <= high) {
            int mid = (low + high) / 2;

            if (sorted[mid] == a[i]) {
                rankValue[i] = mid + 1;
                break;
            }
            else if (sorted[mid] < a[i])
                low = mid + 1;
            else
                high = mid - 1;
        }
    }

    for (int i = 0; i < k; i++)
        update(rankValue[i], 1, unique);

    int best = sorted[kth((k + 1) / 2, unique) - 1];
    int bestStart = 0;

    for (int i = k; i < n; i++) {
        update(rankValue[i - k], -1, unique);
        update(rankValue[i], 1, unique);

        int median = sorted[kth((k + 1) / 2, unique) - 1];

        if (median > best) {
            best = median;
            bestStart = i - k + 1;
        }
    }

    printf("%d %d\n", best, bestStart);

    return 0;
}
