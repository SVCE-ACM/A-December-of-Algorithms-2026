import heapq
m, n = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(m)]
visited = [[False] * n for _ in range(m)]

heap = []

# Add boundary cells to min heap
for i in range(m):
    for j in range(n):
        if i == 0 or j == 0 or i == m - 1 or j == n - 1:
            heapq.heappush(heap, (grid[i][j], i, j))
            visited[i][j] = True

water = 0

directions = [(0, 1), (0, -1), (1, 0), (-1, 0)]

while heap:
    h, x, y = heapq.heappop(heap)

    for dx, dy in directions:
        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and not visited[nx][ny]:

            visited[nx][ny] = True

            if grid[nx][ny] < h:
                water += h - grid[nx][ny]

            new_height = max(h, grid[nx][ny])

            heapq.heappush(heap, (new_height, nx, ny))

print(water)