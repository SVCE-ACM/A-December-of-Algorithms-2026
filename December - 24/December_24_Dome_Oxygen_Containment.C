#include <stdio.h>
#include <stdlib.h>

typedef struct { int height, pos; } Node;

void push(Node *h, int *size, Node x)
{
    int i = ++(*size);
    while (i > 1 && h[i / 2].height > x.height)
    {
        h[i] = h[i / 2];
        i /= 2;
    }
    h[i] = x;
}

Node pop(Node *h, int *size)
{
    Node result = h[1], last = h[(*size)--];
    int i = 1;
    while (i * 2 <= *size)
    {
        int c = i * 2;
        if (c + 1 <= *size && h[c + 1].height < h[c].height) c++;
        if (h[c].height >= last.height) break;
        h[i] = h[c];
        i = c;
    }
    if (*size > 0) h[i] = last;
    return result;
}

int main(void)
{
    int m, n;
    scanf("%d %d", &m, &n);
    int total = m * n;

    int *a = malloc((size_t)total * sizeof(int));
    unsigned char *seen = calloc((size_t)total, 1);
    Node *heap = malloc(((size_t)total + 1) * sizeof(Node));
    if (!a || !seen || !heap) return 1;

    for (int i = 0; i < total; i++) scanf("%d", &a[i]);

    int size = 0;
    for (int r = 0; r < m; r++)
        for (int c = 0; c < n; c++)
            if (r == 0 || r == m - 1 || c == 0 || c == n - 1)
            {
                int p = r * n + c;
                if (!seen[p])
                {
                    seen[p] = 1;
                    push(heap, &size, (Node){a[p], p});
                }
            }

    long long water = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (size > 0)
    {
        Node cur = pop(heap, &size);
        int r = cur.pos / n, c = cur.pos % n;

        for (int d = 0; d < 4; d++)
        {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;

            int p = nr * n + nc;
            if (seen[p]) continue;
            seen[p] = 1;

            if (a[p] < cur.height)
                water += cur.height - a[p];

            int level = a[p] > cur.height ? a[p] : cur.height;
            push(heap, &size, (Node){level, p});
        }
    }

    printf("%lld\n", water);
    free(a); free(seen); free(heap);
    return 0;
}
