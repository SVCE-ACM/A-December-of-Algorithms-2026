m,n = map(int,input().split())
grid = []
paths = 0
total = 0

for i in range(m):
    row = list(map(int,input().split()))
    grid.append(row)

total = 0

for i in range(m):
    for j in range(n):
        if grid[i][j] != -1:
            total = total + 1
        if grid[i][j] == 1:
            sr,sc = i,j

def dfs(r,c,count):
    global paths
    if r<0 or r>=m or c<0 or c>=n:
        return
    if grid[r][c] == -1:
        return
    if grid[r][c] == -2:
        return
    if grid[r][c] == 2:
        if count == total-1:
            paths = paths + 1
        return

    temp = grid[r][c]
    grid[r][c] = -2

    dfs(r+1,c,count+1)
    dfs(r-1,c,count+1)
    dfs(r,c+1,count+1)
    dfs(r,c-1,count+1)

    grid[r][c] = temp
    
dfs(sr,sc,0)

print(paths)