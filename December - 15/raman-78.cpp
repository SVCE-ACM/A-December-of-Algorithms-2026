#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    int fields = 0;
    int largestArea = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) {
                fields++;

                queue<pair<int, int>> q;
                q.push({i, j});
                grid[i][j] = 0;

                int area = 0;

                while (!q.empty()) {
                    auto [x, y] = q.front();
                    q.pop();

                    area++;

                    for (int d = 0; d < 4; d++) {
                        int nx = x + dx[d];
                        int ny = y + dy[d];

                        if (nx >= 0 && nx < m &&
                            ny >= 0 && ny < n &&
                            grid[nx][ny] == 1) {

                            grid[nx][ny] = 0;
                            q.push({nx, ny});
                        }
                    }
                }

                largestArea = max(largestArea, area);
            }
        }
    }

    cout << fields << " " << largestArea;

    return 0;
}