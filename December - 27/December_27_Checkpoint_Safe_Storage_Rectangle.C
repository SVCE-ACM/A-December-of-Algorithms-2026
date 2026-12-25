
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, p;
    scanf("%d %d", &n, &p);

    long long *h = malloc((size_t)n * sizeof(long long));
    long long *w = malloc((size_t)n * sizeof(long long));
    long long *prefix = malloc((size_t)(n + 1) * sizeof(long long));

    int *left = malloc((size_t)n * sizeof(int));
    int *right = malloc((size_t)n * sizeof(int));
    int *stack = malloc((size_t)n * sizeof(int));

    if (!h || !w || !prefix || !left || !right || !stack)
        return 1;

    for (int i = 0; i < n; i++)
        scanf("%lld", &h[i]);

    for (int i = 0; i < n; i++)
        scanf("%lld", &w[i]);

    // Build prefix sums of widths
    prefix[0] = 0;

    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] + w[i];

    int top = -1;

    // Find nearest strictly smaller bar on the left
    for (int i = 0; i < n; i++)
    {
        while (top >= 0 && h[stack[top]] >= h[i])
            top--;

        left[i] = (top == -1) ? 0 : stack[top] + 1;

        stack[++top] = i;
    }

    top = -1;

    // Find nearest strictly smaller bar on the right
    for (int i = n - 1; i >= 0; i--)
    {
        while (top >= 0 && h[stack[top]] >= h[i])
            top--;

        right[i] = (top == -1) ? n - 1 : stack[top] - 1;

        stack[++top] = i;
    }

    long long best = 0;

    // Consider rectangles whose minimum-height bar is i
    for (int i = 0; i < n; i++)
    {
        // The rectangle must contain checkpoint P
        if (left[i] <= p && p <= right[i])
        {
            long long width =
                prefix[right[i] + 1] - prefix[left[i]];

            long long area = h[i] * width;

            if (area > best)
                best = area;
        }
    }

    printf("%lld\n", best);

    free(h);
    free(w);
    free(prefix);
    free(left);
    free(right);
    free(stack);

    return 0;
}
