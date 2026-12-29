
#include <stdio.h>

#define MAX 200005

int head[MAX], to[MAX], next[MAX];
int indegree[MAX], heap[MAX], order[MAX];
int heapSize = 0;

void push(int x)
{
    int i = ++heapSize;

    while (i > 1 && heap[i / 2] > x) {
        heap[i] = heap[i / 2];
        i /= 2;
    }

    heap[i] = x;
}

int pop()
{
    int result = heap[1];
    int x = heap[heapSize--];

    int i = 1, child;

    while (i * 2 <= heapSize) {
        child = i * 2;

        if (child + 1 <= heapSize &&
            heap[child + 1] < heap[child])
            child++;

        if (heap[child] >= x)
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = x;
    return result;
}

int main()
{
    int n, m;
    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++)
        head[i] = -1;

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);

        to[i] = v;
        next[i] = head[u];
        head[u] = i;

        indegree[v]++;
    }

    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            push(i);

    int count = 0;

    while (heapSize > 0) {
        int u = pop();

        order[count++] = u;

        for (int e = head[u]; e != -1; e = next[e]) {
            int v = to[e];

            indegree[v]--;

            if (indegree[v] == 0)
                push(v);
        }
    }

    if (count != n) {
        printf("-1");
    }
    else {
        for (int i = 0; i < n; i++) {
            if (i > 0)
                printf(" ");

            printf("%d", order[i]);
        }
    }

    return 0;
}
