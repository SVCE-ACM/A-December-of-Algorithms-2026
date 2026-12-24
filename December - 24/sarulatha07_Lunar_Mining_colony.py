
import heapq

m, n = map(int, input().split())

grid = []
for i in range(m):
    grid.append(list(map(int, input().split())))

visited = [[False] * n for i in range(m)]

heap = []

for i in range(m):
    for j in range(n):
        if i == 0 or j == 0 or i == m-1 or j == n-1:
            heapq.heappush(heap, (grid[i][j], i, j))
            visited[i][j] = True

directions = [(0,1), (0,-1), (1,0), (-1,0)]

water = 0

while heap:
    height, x, y = heapq.heappop(heap)

    for dx, dy in directions:
        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and not visited[nx][ny]:

            visited[nx][ny] = True

            if grid[nx][ny] < height:
                water += height - grid[nx][ny]

            new_height = max(height, grid[nx][ny])

            heapq.heappush(heap, (new_height, nx, ny))

print(water)
