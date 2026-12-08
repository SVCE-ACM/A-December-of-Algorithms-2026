#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<int>> height(m, vector<int>(n));
    vector<vector<bool>> visited(m, vector<bool>(n, false));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> height[i][j];
        }
    }

    priority_queue<
        pair<int, pair<int, int>>,
        vector<pair<int, pair<int, int>>>,
        greater<pair<int, pair<int, int>>>
    > pq;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 || j == 0 || i == m - 1 || j == n - 1) {
                pq.push({height[i][j], {i, j}});
                visited[i][j] = true;
            }
        }
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    long long water = 0;

    while (!pq.empty()) {
        auto current = pq.top();
        pq.pop();

        int h = current.first;
        int x = current.second.first;
        int y = current.second.second;

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx < 0 || nx >= m || ny < 0 || ny >= n || visited[nx][ny]) {
                continue;
            }

            visited[nx][ny] = true;

            if (height[nx][ny] < h) {
                water += h - height[nx][ny];
            }

            pq.push({max(h, height[nx][ny]), {nx, ny}});
        }
    }

    cout << water;

    return 0;
}