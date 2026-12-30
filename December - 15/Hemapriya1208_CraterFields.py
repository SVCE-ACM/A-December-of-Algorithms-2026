m, n = map(int, input().split())

grid = [list(map(int, input().split())) for _ in range(m)]

visited = [[False] * n for _ in range(m)]

count = 0
largest = 0

directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

for i in range(m):
    for j in range(n):
        if grid[i][j] == 1 and not visited[i][j]:
            count += 1
            area = 0
            stack = [(i, j)]
            visited[i][j] = True

            while stack:
                x, y = stack.pop()
                area += 1

                for dx, dy in directions:
                    nx = x + dx
                    ny = y + dy

                    if 0 <= nx < m and 0 <= ny < n:
                        if grid[nx][ny] == 1 and not visited[nx][ny]:
                            visited[nx][ny] = True
                            stack.append((nx, ny))

            largest = max(largest, area)

print(count, largest)