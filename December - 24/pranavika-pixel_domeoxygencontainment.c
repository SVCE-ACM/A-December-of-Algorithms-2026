#include <stdio.h>

#define MAX 40005

int m, n, visited[200][200];

typedef struct {
    int r, c, h;
} Cell;

Cell heap[MAX];
int size = 0;

void push(int r, int c, int h)
{
    int i = ++size;

    while (i > 1 && heap[i / 2].h > h)
    {
        heap[i] = heap[i / 2];
        i /= 2;
    }

    heap[i] = (Cell){r, c, h};
}

Cell pop()
{
    Cell result = heap[1];
    Cell last = heap[size--];

    int i = 1, child;

    while (i * 2 <= size)
    {
        child = i * 2;

        if (child + 1 <= size &&
            heap[child + 1].h < heap[child].h)
            child++;

        if (heap[child].h >= last.h)
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = last;
    return result;
}

int main()
{
    int height[200][200];

    scanf("%d %d", &m, &n);

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &height[i][j]);

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == 0 || j == 0 || i == m - 1 || j == n - 1)
            {
                if (!visited[i][j])
                {
                    push(i, j, height[i][j]);
                    visited[i][j] = 1;
                }
            }
        }
    }

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    long long water = 0;

    while (size > 0)
    {
        Cell cur = pop();

        for (int d = 0; d < 4; d++)
        {
            int r = cur.r + dr[d];
            int c = cur.c + dc[d];

            if (r < 0 || r >= m || c < 0 || c >= n)
                continue;

            if (visited[r][c])
                continue;

            visited[r][c] = 1;

            if (height[r][c] < cur.h)
                water += cur.h - height[r][c];

            int newHeight = height[r][c] > cur.h ?
                            height[r][c] : cur.h;

            push(r, c, newHeight);
        }
    }

    printf("%lld\n", water);

    return 0;
}