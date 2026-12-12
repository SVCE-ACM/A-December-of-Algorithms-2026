import heapq

print("DOME OXYGEN CONTAINMENT")

m, n = map(int, input("Enter the number of rows and columns: ").split())

height = []

print("Enter the height of each cell:")

for i in range(m):
    height.append(list(map(int, input().split())))

visited = [[False] * n for _ in range(m)]

heap = []

# Add all boundary cells
for i in range(m):
    for j in range(n):

        if i == 0 or i == m - 1 or j == 0 or j == n - 1:
            heapq.heappush(heap, (height[i][j], i, j))
            visited[i][j] = True

directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

water = 0

while heap:

    h, x, y = heapq.heappop(heap)

    for dx, dy in directions:
        nx = x + dx
        ny = y + dy

        if 0 <= nx < m and 0 <= ny < n and not visited[nx][ny]:

            visited[nx][ny] = True

            if height[nx][ny] < h:
                water += h - height[nx][ny]

            new_height = max(height[nx][ny], h)

            heapq.heappush(heap, (new_height, nx, ny))

print("Total trapped volume:", water)
