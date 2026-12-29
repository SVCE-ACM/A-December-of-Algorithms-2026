
#include <stdio.h>

#define MAX 300

int grid[MAX][MAX];
int queue[MAX * MAX];

int main()
{
    int m, n;
    scanf("%d %d", &m, &n);

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &grid[i][j]);

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    int islands = 0, largest = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {

            if (grid[i][j] == 1) {

                islands++;

                int front = 0, rear = 0;
                int area = 0;

                queue[rear++] = i * n + j;
                grid[i][j] = 0;

                while (front < rear) {

                    int current = queue[front++];
                    int r = current / n;
                    int c = current % n;

                    area++;

                    for (int d = 0; d < 4; d++) {

                        int nr = r + dr[d];
                        int nc = c + dc[d];

                        if (nr >= 0 && nr < m &&
                            nc >= 0 && nc < n &&
                            grid[nr][nc] == 1) {

                            grid[nr][nc] = 0;
                            queue[rear++] = nr * n + nc;
                        }
                    }
                }

                if (area > largest)
                    largest = area;
            }
        }
    }

    printf("%d %d\n", islands, largest);

    return 0;
}
