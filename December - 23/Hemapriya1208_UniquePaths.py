m, n = map(int, input().split())

grid = [list(map(int, input().split())) for _ in range(m)]

total = 0
start_x = 0
start_y = 0

for i in range(m):
    for j in range(n):
        if grid[i][j] == 1:
            start_x, start_y = i, j
        if grid[i][j] != -1:
            total += 1

def dfs(x, y, count):
    if grid[x][y] == 2:
        return 1 if count == total else 0

    temp = grid[x][y]
    grid[x][y] = -1

    paths = 0

    directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

    for dx, dy in directions:
        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and grid[nx][ny] != -1:
            paths += dfs(nx, ny, count + 1)

    grid[x][y] = temp

    return paths

print(dfs(start_x, start_y, 1))

     
