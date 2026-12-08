#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n));
    queue<pair<int, int>> q;

    int healthy = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];

            if (grid[i][j] == 2) {
                q.push({i, j});
            }
            else if (grid[i][j] == 1) {
                healthy++;
            }
        }
    }

    if (healthy == 0) {
        cout << 0;
        return 0;
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    int minutes = 0;

    while (!q.empty() && healthy > 0) {
        int size = q.size();
        bool spread = false;

        for (int i = 0; i < size; i++) {
            auto [x, y] = q.front();
            q.pop();

            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d];
                int ny = y + dy[d];

                if (nx >= 0 && nx < m &&
                    ny >= 0 && ny < n &&
                    grid[nx][ny] == 1) {

                    grid[nx][ny] = 2;
                    healthy--;
                    q.push({nx, ny});
                    spread = true;
                }
            }
        }

        if (spread) {
            minutes++;
        }
    }

    if (healthy > 0) {
        cout << -1;
    }
    else {
        cout << minutes;
    }

    return 0;
}