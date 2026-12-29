#include <stdio.h>

int main()
{
    int m, n;
    int grid[300][300];
    int qr[90000], qc[90000];

    scanf("%d %d", &m, &n);

    int fresh = 0;
    int front = 0, rear = 0;

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &grid[i][j]);

            if (grid[i][j] == 1)
                fresh++;

            if (grid[i][j] == 2)
            {
                qr[rear] = i;
                qc[rear] = j;
                rear++;
            }
        }
    }

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    int time = 0;

    while (front < rear && fresh > 0)
    {
        int size = rear - front;
        int changed = 0;

        for (int k = 0; k < size; k++)
        {
            int r = qr[front];
            int c = qc[front];
            front++;

            for (int d = 0; d < 4; d++)
            {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < m && nc >= 0 && nc < n &&
                    grid[nr][nc] == 1)
                {
                    grid[nr][nc] = 2;
                    fresh--;

                    qr[rear] = nr;
                    qc[rear] = nc;
                    rear++;

                    changed = 1;
                }
            }
        }

        if (changed)
            time++;
    }

    if (fresh > 0)
        printf("-1");
    else
        printf("%d", time);

    return 0;
}