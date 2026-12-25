#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int to;
    int next;
} Edge;

void heapPush(int *heap, int *size, int value)
{
    int i = ++(*size);
    while (i > 1 && heap[i / 2] > value)
    {
        heap[i] = heap[i / 2];
        i /= 2;
    }
    heap[i] = value;
}

int heapPop(int *heap, int *size)
{
    int result = heap[1];
    int last = heap[(*size)--];
    int i = 1;

    while (i * 2 <= *size)
    {
        int child = i * 2;
        if (child + 1 <= *size && heap[child + 1] < heap[child])
            child++;
        if (heap[child] >= last) break;
        heap[i] = heap[child];
        i = child;
    }

    if (*size > 0) heap[i] = last;
    return result;
}

int main(void)
{
    int n, m;
    scanf("%d %d", &n, &m);

    int *head = malloc((size_t)n * sizeof(int));
    int *indegree = calloc((size_t)n, sizeof(int));
    int *heap = malloc((size_t)(n + 1) * sizeof(int));
    int *answer = malloc((size_t)n * sizeof(int));
    Edge *edges = malloc((size_t)m * sizeof(Edge));

    if (!head || !indegree || !heap || !answer || (m > 0 && !edges))
        return 1;

    for (int i = 0; i < n; i++) head[i] = -1;

    int edgeCount = 0;
    for (int i = 0; i < m; i++)
    {
        int a, b;
        scanf("%d %d", &a, &b);

        edges[edgeCount].to = b;
        edges[edgeCount].next = head[a];
        head[a] = edgeCount++;
        indegree[b]++;
    }

    int heapSize = 0;
    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            heapPush(heap, &heapSize, i);

    int count = 0;

    while (heapSize > 0)
    {
        int u = heapPop(heap, &heapSize);
        answer[count++] = u;

        for (int e = head[u]; e != -1; e = edges[e].next)
        {
            int v = edges[e].to;
            indegree[v]--;
            if (indegree[v] == 0)
                heapPush(heap, &heapSize, v);
        }
    }

    if (count != n)
        printf("-1\n");
    else
    {
        for (int i = 0; i < n; i++)
            printf("%s%d", i == 0 ? "" : " ", answer[i]);
        printf("\n");
    }

    free(head);
    free(indegree);
    free(heap);
    free(answer);
    free(edges);
    return 0;
}
