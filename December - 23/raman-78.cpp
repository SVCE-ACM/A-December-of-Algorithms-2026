#include <iostream>
#include <vector>
using namespace std;

int m, n;
int total = 0;
int answer = 0;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

vector<vector<int>> grid;

void dfs(int x, int y, int visited) {
    if (grid[x][y] == 2) {
        if (visited == total) {
            answer++;
        }
        return;
    }

    int temp = grid[x][y];
    grid[x][y] = -1;

    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];

        if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
            grid[nx][ny] != -1) {
            dfs(nx, ny, visited + 1);
        }
    }

    grid[x][y] = temp;
}

int main() {
    cin >> m >> n;

    grid.resize(m, vector<int>(n));

    int sx = 0, sy = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];

            if (grid[i][j] != -1) {
                total++;
            }

            if (grid[i][j] == 1) {
                sx = i;
                sy = j;
            }
        }
    }

    dfs(sx, sy, 1);

    cout << answer;

    return 0;
}