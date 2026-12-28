m, n = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(m)]

total = 0
sx = sy = 0

# Find starting position and count non-obstacle cells
for i in range(m):
    for j in range(n):
        if grid[i][j] != -1:
            total += 1

        if grid[i][j] == 1:
            sx, sy = i, j

ans = 0

def dfs(x, y, count):
    global ans

    if grid[x][y] == 2:
        if count == total:
            ans += 1
        return

    temp = grid[x][y]
    grid[x][y] = -1

    directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

    for dx, dy in directions:
        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and grid[nx][ny] != -1:
            dfs(nx, ny, count + 1)

    grid[x][y] = temp

dfs(sx, sy, 1)

print(ans)