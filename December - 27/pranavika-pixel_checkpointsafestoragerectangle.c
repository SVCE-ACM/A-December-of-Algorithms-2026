
#include <stdio.h>

#define MAX 200005

int h[MAX], w[MAX];
int left[MAX], right[MAX], stack[MAX];
long long prefix[MAX];

int main()
{
    int n, p;
    scanf("%d %d", &n, &p);

    for (int i = 0; i < n; i++)
        scanf("%d", &h[i]);

    for (int i = 0; i < n; i++) {
        scanf("%d", &w[i]);
        prefix[i + 1] = prefix[i] + w[i];
    }

    int top = -1;

    // Nearest smaller bar on the left
    for (int i = 0; i < n; i++) {
        while (top >= 0 && h[stack[top]] >= h[i])
            top--;

        left[i] = (top == -1) ? -1 : stack[top];
        stack[++top] = i;
    }

    top = -1;

    // Nearest smaller bar on the right
    for (int i = n - 1; i >= 0; i--) {
        while (top >= 0 && h[stack[top]] >= h[i])
            top--;

        right[i] = (top == -1) ? n : stack[top];
        stack[++top] = i;
    }

    long long answer = 0;

    for (int i = 0; i < n; i++) {
        if (left[i] < p && right[i] > p) {
            long long width =
                prefix[right[i]] - prefix[left[i] + 1];

            long long area = (long long)h[i] * width;

            if (area > answer)
                answer = area;
        }
    }

    printf("%lld\n", answer);

    return 0;
}
