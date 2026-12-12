print("CRATER FIELDS")

m, n = map(int, input("Enter the number of rows and columns: ").split())

grid = []

print("Enter the grid row by row (0 or 1):")

for i in range(m):
    row = list(map(int, input().split()))
    grid.append(row)

visited = [[False] * n for _ in range(m)]

directions = [(1, 0), (-1, 0), (0, 1), (0, -1)]

fields = 0
largest_area = 0

for i in range(m):
    for j in range(n):

        if grid[i][j] == 1 and not visited[i][j]:

            fields += 1
            area = 0

            stack = [(i, j)]
            visited[i][j] = True

            while stack:
                x, y = stack.pop()
                area += 1

                for dx, dy in directions:
                    nx = x + dx
                    ny = y + dy

                    if (0 <= nx < m and 0 <= ny < n
                            and grid[nx][ny] == 1
                            and not visited[nx][ny]):

                        visited[nx][ny] = True
                        stack.append((nx, ny))

            largest_area = max(largest_area, area)

print(fields, largest_area)
