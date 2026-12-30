from collections import deque

m, n = map(int, input().split())

grid = [list(map(int, input().split())) for _ in range(m)]

q = deque()
healthy = 0

for i in range(m):
    for j in range(n):
        if grid[i][j] == 2:
            q.append((i, j))
        elif grid[i][j] == 1:
            healthy += 1

minutes = 0
directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

while q and healthy > 0:
    size = len(q)
    minutes += 1

    for _ in range(size):
        x, y = q.popleft()

        for dx, dy in directions:
            nx = x + dx
            ny = y + dy

            if 0 <= nx < m and 0 <= ny < n:
                if grid[nx][ny] == 1:
                    grid[nx][ny] = 2
                    healthy -= 1
                    q.append((nx, ny))

if healthy > 0:
    print(-1)
else:
    print(minutes)
     