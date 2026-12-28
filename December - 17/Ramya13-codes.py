from collections import deque

m, n = map(int, input().split())

grid = [list(map(int, input().split())) for _ in range(m)]

q = deque()
healthy = 0

# Find all infected plants and count healthy plants
for i in range(m):
    for j in range(n):
        if grid[i][j] == 2:
            q.append((i, j))
        elif grid[i][j] == 1:
            healthy += 1

minutes = 0

# BFS traversal
directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

while q and healthy > 0:
    for _ in range(len(q)):
        x, y = q.popleft()

        for dx, dy in directions:
            nx, ny = x + dx, y + dy

            if 0 <= nx < m and 0 <= ny < n and grid[nx][ny] == 1:
                grid[nx][ny] = 2
                healthy -= 1
                q.append((nx, ny))

    minutes += 1

if healthy == 0:
    print(minutes)
else:
    print(-1)