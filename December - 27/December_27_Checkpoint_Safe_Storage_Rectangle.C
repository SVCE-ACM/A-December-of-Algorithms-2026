#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, p;
    scanf("%d %d", &n, &p);

    long long *h = malloc((size_t)n * sizeof(long long));
    long long *w = malloc((size_t)n * sizeof(long long));
    if (!h || !w) return 1;

    for (int i = 0; i < n; i++) scanf("%lld", &h[i]);
    for (int i = 0; i < n; i++) scanf("%lld", &w[i]);

    int left = p, right = p;
    long long minHeight = h[p];
    long long width = w[p];
    long long best = minHeight * width;

    while (left > 0 || right < n - 1)
    {
        if (left == 0)
        {
            right++;
            if (h[right] < minHeight) minHeight = h[right];
            width += w[right];
        }
        else if (right == n - 1)
        {
            left--;
            if (h[left] < minHeight) minHeight = h[left];
            width += w[left];
        }
        else if (h[left - 1] >= h[right + 1])
        {
            left--;
            if (h[left] < minHeight) minHeight = h[left];
            width += w[left];
        }
        else
        {
            right++;
            if (h[right] < minHeight) minHeight = h[right];
            width += w[right];
        }

        long long area = minHeight * width;
        if (area > best) best = area;
    }

    printf("%lld\n", best);
    free(h); free(w);
    return 0;
}
