

from collections import deque

m, n = map(int, input().split())

grid = []
q = deque()
healthy = 0

for i in range(m):
    row = list(map(int, input().split()))
    grid.append(row)

    for j in range(n):
        if grid[i][j] == 2:
            q.append((i, j))
        elif grid[i][j] == 1:
            healthy += 1

minutes = 0

directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

while q and healthy > 0:
    size = len(q)

    for _ in range(size):
        r, c = q.popleft()

        for dr, dc in directions:
            nr = r + dr
            nc = c + dc

            if 0 <= nr < m and 0 <= nc < n and grid[nr][nc] == 1:
                grid[nr][nc] = 2
                healthy -= 1
                q.append((nr, nc))

    minutes += 1

if healthy == 0:
    print(minutes)
else:
    print(-1)

