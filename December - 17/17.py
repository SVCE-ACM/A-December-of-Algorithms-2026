from collections import deque

print("SPORE SPREAD")

m, n = map(int, input("Enter the number of rows and columns: ").split())

grid = []

print("Enter the grid values (0 = empty, 1 = healthy, 2 = infected):")

for i in range(m):
    grid.append(list(map(int, input().split())))

queue = deque()
healthy = 0

for i in range(m):
    for j in range(n):
        if grid[i][j] == 2:
            queue.append((i, j, 0))
        elif grid[i][j] == 1:
            healthy += 1

directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

minutes = 0

while queue:
    x, y, time = queue.popleft()
    minutes = max(minutes, time)

    for dx, dy in directions:
        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and grid[nx][ny] == 1:
            grid[nx][ny] = 2
            healthy -= 1
            queue.append((nx, ny, time + 1))

if healthy > 0:
    print(-1)
else:
    print(minutes)
    