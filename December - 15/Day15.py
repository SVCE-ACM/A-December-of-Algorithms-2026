m,n=map(int,input().split())
grid=[list(map(int,input().split())) for _ in range(m)]
visited = [[False] * n for _ in range(m)]
directions=[(0,1),(0,-1),(1,0),(-1,0)]
def dfs(r,c):
  visited[r][c]=True
  area=1
  for dr,dc in directions:
    nr=r+dr
    nc=c+dc
    if(0<=nr<m and 0 <= nc < n
       and grid[nr][nc]==1
       and not visited[nr][nc]):
         area += dfs(nr,nc)
  return area
fields=0
largest=0
for i in range(m):
  for j in range(n):
    if grid[i][j]==1 and not visited[i][j]:
      fields+=1
      area = dfs(i,j)
      largest=max(largest,area)
print(fields,largest)
