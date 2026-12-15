
m, n = map(int, input().split())

grid = []
for i in range(m):
    grid.append(list(map(int, input().split())))

visited = [[False] * n for i in range(m)]

def dfs(r, c):
    if r < 0 or r >= m or c < 0 or c >= n:
        return 0

    if grid[r][c] == 0 or visited[r][c]:
        return 0

    visited[r][c] = True

    count = 1

    count += dfs(r + 1, c)
    count += dfs(r - 1, c)
    count += dfs(r, c + 1)
    count += dfs(r, c - 1)

    return count

fields = 0
largest = 0

for i in range(m):
    for j in range(n):
        if grid[i][j] == 1 and not visited[i][j]:
            area = dfs(i, j)
            fields += 1
            largest = max(largest, area)

print(fields, largest)
