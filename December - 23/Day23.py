m, n = map(int, input().split())
grid = []
for _ in range(m):
    grid.append(list(map(int, input().split())))
empty = 0
start = (0, 0)
for i in range(m):
    for j in range(n):
        if grid[i][j] == 1:
            start = (i, j)
        if grid[i][j] == 0:
            empty += 1
def dfs(x, y, remaining):
    if grid[x][y] == 2:
        return 1 if remaining == 0 else 0
    temp = grid[x][y]
    grid[x][y] = -1
    paths = 0
    directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]
    for dx, dy in directions:
        nx = x + dx
        ny = y + dy
        if 0 <= nx < m and 0 <= ny < n:
            if grid[nx][ny] == 0:
                paths += dfs(nx, ny, remaining - 1)
            elif grid[nx][ny] == 2:
                paths += dfs(nx, ny, remaining)
    grid[x][y] = temp
    return paths
print(dfs(start[0], start[1], empty))
