print("UNIQUE PATHS")

m, n = map(int, input("Enter the number of rows and columns: ").split())

grid = []

print("Enter the grid (-1 = obstacle, 0 = empty, 1 = start, 2 = end):")

for i in range(m):
    grid.append(list(map(int, input().split())))

start = None
empty_cells = 0

for i in range(m):
    for j in range(n):
        if grid[i][j] == 1:
            start = (i, j)

        if grid[i][j] != -1:
            empty_cells += 1

def dfs(x, y, remaining):

    if not (0 <= x < m and 0 <= y < n):
        return 0

    if grid[x][y] == -1:
        return 0

    if grid[x][y] == 2:
        return 1 if remaining == 1 else 0

    temp = grid[x][y]
    grid[x][y] = -1

    paths = 0

    paths += dfs(x + 1, y, remaining - 1)
    paths += dfs(x - 1, y, remaining - 1)
    paths += dfs(x, y + 1, remaining - 1)
    paths += dfs(x, y - 1, remaining - 1)

    grid[x][y] = temp

    return paths

result = dfs(start[0], start[1], empty_cells)

print(result)
