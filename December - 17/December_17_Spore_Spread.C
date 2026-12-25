#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int m, n;
    scanf("%d %d", &m, &n);

    int total = m * n;
    int *grid = malloc((size_t)total * sizeof(int));
    int *queue = malloc((size_t)total * sizeof(int));

    if (grid == NULL || queue == NULL)
    {
        free(grid);
        free(queue);
        return 1;
    }

    int front = 0, back = 0, healthy = 0;

    for (int i = 0; i < total; i++)
    {
        scanf("%d", &grid[i]);
        if (grid[i] == 2)
            queue[back++] = i;
        else if (grid[i] == 1)
            healthy++;
    }

    int minutes = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (front < back && healthy > 0)
    {
        int levelEnd = back;

        while (front < levelEnd)
        {
            int pos = queue[front++];
            int r = pos / n;
            int c = pos % n;

            for (int d = 0; d < 4; d++)
            {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < m && nc >= 0 && nc < n)
                {
                    int next = nr * n + nc;
                    if (grid[next] == 1)
                    {
                        grid[next] = 2;
                        healthy--;
                        queue[back++] = next;
                    }
                }
            }
        }

        minutes++;
    }

    printf("%d\n", healthy == 0 ? minutes : -1);

    free(grid);
    free(queue);
    return 0;
}
