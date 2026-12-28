m, n = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(m)]
visited = [[False] * n for _ in range(m)]

count = 0
largest = 0

def dfs(r, c):
    if r < 0 or r >= m or c < 0 or c >= n:
        return 0

    if grid[r][c] == 0 or visited[r][c]:
        return 0

    visited[r][c] = True

    area = 1

    area += dfs(r + 1, c)
    area += dfs(r - 1, c)
    area += dfs(r, c + 1)
    area += dfs(r, c - 1)

    return area

for i in range(m):
    for j in range(n):

        if grid[i][j] == 1 and not visited[i][j]:
            count += 1

            area = dfs(i, j)

            largest = max(largest, area)
print(count, largest)