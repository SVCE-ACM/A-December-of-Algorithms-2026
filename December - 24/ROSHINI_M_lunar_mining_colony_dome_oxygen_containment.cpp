
#include <bits/stdc++.h>
using namespace std;

int trapRainWater(vector<vector<int>>& heightMap) {

    int m = heightMap.size();
    int n = heightMap[0].size();

    if (m < 3 || n < 3)
        return 0;

    // Min-Heap: {height, row, column}
    priority_queue<
        tuple<int, int, int>,
        vector<tuple<int, int, int>>,
        greater<tuple<int, int, int>>
    > pq;

    vector<vector<bool>> visited(m, vector<bool>(n, false));

    // Add all boundary cells to the heap
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {

            if (i == 0 || j == 0 || i == m - 1 || j == n - 1) {

                pq.push({heightMap[i][j], i, j});
                visited[i][j] = true;
            }
        }
    }

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    int water = 0;

    while (!pq.empty()) {

        auto [h, r, c] = pq.top();
        pq.pop();

        // Explore four neighbouring cells
        for (int d = 0; d < 4; d++) {

            int nr = r + dx[d];
            int nc = c + dy[d];

            if (nr < 0 || nr >= m || nc < 0 || nc >= n)
                continue;

            if (visited[nr][nc])
                continue;

            visited[nr][nc] = true;

            // Calculate trapped water
            water += max(0, h - heightMap[nr][nc]);

            // Effective boundary height
            int newHeight = max(h, heightMap[nr][nc]);

            pq.push({newHeight, nr, nc});
        }
    }

    return water;
}

int main() {

    int m, n;
    cin >> m >> n;

    vector<vector<int>> pressureMap(m, vector<int>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> pressureMap[i][j];
        }
    }

    cout << trapRainWater(pressureMap) << endl;

    return 0;
}
