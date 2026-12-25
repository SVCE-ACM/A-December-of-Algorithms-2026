#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(void)
{
    int n;
    scanf("%d", &n);

    int *token = malloc((size_t)n * sizeof(int));
    int *value = malloc((size_t)n * sizeof(int));
    int *left = malloc((size_t)n * sizeof(int));
    int *right = malloc((size_t)n * sizeof(int));
    int *order = malloc((size_t)n * sizeof(int));
    int *stack = malloc((size_t)n * sizeof(int));
    long long *down = malloc((size_t)n * sizeof(long long));

    if (!token || !value || !left || !right || !order || !stack || !down)
        return 1;

    for (int i = 0; i < n; i++) scanf("%d", &token[i]);
    if (token[0] == -1) { printf("0\n"); return 0; }

    int nodes = 1;
    value[0] = token[0];
    left[0] = right[0] = -1;

    int q[100000], front = 0, back = 0, nextToken = 1;
    q[back++] = 0;

    while (front < back && nextToken < n)
    {
        int parent = q[front++];

        if (nextToken < n && token[nextToken] != -1)
        {
            int id = nodes++;
            value[id] = token[nextToken];
            left[id] = right[id] = -1;
            left[parent] = id;
            q[back++] = id;
        }
        nextToken++;

        if (nextToken < n && token[nextToken] != -1)
        {
            int id = nodes++;
            value[id] = token[nextToken];
            left[id] = right[id] = -1;
            right[parent] = id;
            q[back++] = id;
        }
        nextToken++;
    }

    int top = 0, count = 0;
    stack[top++] = 0;
    while (top > 0)
    {
        int u = stack[--top];
        order[count++] = u;
        if (left[u] != -1) stack[top++] = left[u];
        if (right[u] != -1) stack[top++] = right[u];
    }

    long long answer = LLONG_MIN;
    for (int i = count - 1; i >= 0; i--)
    {
        int u = order[i];
        long long l = (left[u] == -1 || down[left[u]] < 0) ? 0 : down[left[u]];
        long long r = (right[u] == -1 || down[right[u]] < 0) ? 0 : down[right[u]];
        long long through = (long long)value[u] + l + r;
        if (through > answer) answer = through;
        down[u] = (long long)value[u] + (l > r ? l : r);
    }

    printf("%lld\n", answer);

    free(token); free(value); free(left); free(right);
    free(order); free(stack); free(down);
    return 0;
}
