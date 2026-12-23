m, n = map(int, input().split())

grid = []
sx = sy = 0
empty = 0

for i in range(m):
    row = list(map(int, input().split()))
    grid.append(row)

    for j in range(n):
        if grid[i][j] == 1:
            sx, sy = i, j

        if grid[i][j] != -1:
            empty += 1

ans = 0

def dfs(x, y, count):

    global ans

    if grid[x][y] == 2:
        if count == empty:
            ans += 1
        return

    temp = grid[x][y]
    grid[x][y] = -1

    directions = [(0,1), (0,-1), (1,0), (-1,0)]

    for dx, dy in directions:

        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and grid[nx][ny] != -1:
            dfs(nx, ny, count + 1)

    grid[x][y] = temp

dfs(sx, sy, 1)

print(ans)