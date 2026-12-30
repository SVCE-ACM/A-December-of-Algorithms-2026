import heapq

m,n = map(int,input().split())

grid = []

for i in range(m):
    row = list(map(int,input().split()))
    grid.append(row)

visited = []

for i in range(m):
    row = [False] * n
    visited.append(row)

heap = []

for i in range(m):
    for j in range(n):
        if i==0 or i==m-1 or j==0 or j ==n-1:
            heapq.heappush(heap,(grid[i][j],i,j))
            visited[i][j] = True

total = 0

while len(heap)>0:
    height,row,col = heapq.heappop(heap)
    dr = [1,-1,0,0]
    dc = [0,0,1,-1]

    for k in range(4):
        new_row = row + dr[k]
        new_col = col + dc[k]

        if new_row >= 0 and new_row < m and new_col >= 0 and new_col<n:
            if visited[new_row][new_col] == False:
                visited[new_row][new_col] = True

                if grid[new_row][new_col] < height:
                                 total = total + height - grid[new_row][new_col]

                if grid[new_row][new_col] > height:
                     new_height = grid[new_row][new_col]
                else:
                     new_height = height

                heapq.heappush(heap,(new_height,new_row,new_col))

print(total)