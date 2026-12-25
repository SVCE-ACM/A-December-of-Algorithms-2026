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

    for (int i = 0; i < total; i++)
        scanf("%d", &grid[i]);

    int fields = 0;
    int largest = 0;

    for (int start = 0; start < total; start++)
    {
        if (grid[start] != 1) continue;

        fields++;
        int front = 0, back = 0;
        int area = 0;

        queue[back++] = start;
        grid[start] = 0;

        while (front < back)
        {
            int pos = queue[front++];
            int r = pos / n;
            int c = pos % n;
            area++;

            int neighbors[4] = {
                (r > 0) ? pos - n : -1,
                (r + 1 < m) ? pos + n : -1,
                (c > 0) ? pos - 1 : -1,
                (c + 1 < n) ? pos + 1 : -1
            };

            for (int k = 0; k < 4; k++)
            {
                int next = neighbors[k];
                if (next != -1 && grid[next] == 1)
                {
                    grid[next] = 0;
                    queue[back++] = next;
                }
            }
        }

        if (area > largest) largest = area;
    }

    printf("%d %d\n", fields, largest);

    free(grid);
    free(queue);
    return 0;
}
