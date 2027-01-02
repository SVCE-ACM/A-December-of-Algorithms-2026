#include <bits/stdc++.h>
using namespace std;

int dfs(const vector<vector<int>>& grid,
        vector<vector<bool>>& visited,
        int row, int col)
{
    int m = grid.size();
    int n = grid[0].size();

    stack<pair<int, int>> st;
    st.push({row, col});
    visited[row][col] = true;

    int area = 0;
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!st.empty())
    {
        auto [r, c] = st.top();
        st.pop();
        area++;

        for (int i = 0; i < 4; i++)
        {
            int newRow = r + dr[i];
            int newCol = c + dc[i];

            if (newRow >= 0 && newRow < m &&
                newCol >= 0 && newCol < n &&
                grid[newRow][newCol] == 1 &&
                !visited[newRow][newCol])
            {
                visited[newRow][newCol] = true;
                st.push({newRow, newCol});
            }
        }
    }

    return area;
}

vector<int> numIsland(const vector<vector<int>>& grid)
{
    int m = grid.size();
    int n = grid[0].size();

    vector<vector<bool>> visited(m, vector<bool>(n, false));
    vector<int> result(2, 0);

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (!visited[i][j] && grid[i][j] == 1)
            {
                result[0]++;
                int newArea = dfs(grid, visited, i, j);
                result[1] = max(result[1], newArea);
            }
        }
    }

    return result;
}

int main()
{
    int m, n;
    cin >> m >> n;

    vector<vector<int>> grid(m, vector<int>(n));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            cin >> grid[i][j];

    vector<int> res = numIsland(grid);
    cout << res[0] << ' ' << res[1];

    return 0;
}