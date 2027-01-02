
#include <bits/stdc++.h>
using namespace std;

int m, n;
int totalCells = 0;
int ans = 0;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

void dfs(vector<vector<int>>& grid, int r, int c, int visited) {

    // Reached the ending cell
    if (grid[r][c] == 2) {
        if (visited == totalCells)
            ans++;
        return;
    }

    // Mark current cell as visited
    int temp = grid[r][c];
    grid[r][c] = -1;

    // Explore all four directions
    for (int d = 0; d < 4; d++) {
        int nr = r + dx[d];
        int nc = c + dy[d];

        // Check boundaries
        if (nr < 0 || nr >= m || nc < 0 || nc >= n)
            continue;

        // Skip obstacles and visited cells
        if (grid[nr][nc] == -1)
            continue;

        dfs(grid, nr, nc, visited + 1);
    }

    // Backtrack: restore the current cell
    grid[r][c] = temp;
}

int main() {
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n));

    int startR = 0, startC = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];

            if (grid[i][j] != -1)
                totalCells++;

            if (grid[i][j] == 1) {
                startR = i;
                startC = j;
            }
        }
    }

    dfs(grid, startR, startC, 1);

    cout << ans << endl;

    return 0;
}
