from collections import deque
m,n = map(int,input().split())
grid = [list(map(int,input().split())) for _ in range(m)]
q = deque()
healthy = 0
for i in range(m):
  for j in range(n):
    if grid[i][j] == 2:
      q.append((i,j))
    elif grid[i][j] == 1:
      healthy += 1
directions = [(0,1),(0,-1),(1,0),(-1,0)]
minutes = 0
while q and healthy > 0:
  size = len(q)
  infected = False
  for _ in range(size):
    r,c = q.popleft()
    for dr , dc in directions:
      nr = r + dr
      nc = c + dc
      if (0 <= nr < m and 0 <= nc < n and grid[nr][nc] == 1):
        grid[nr][nc] = 2
        healthy -= 1
        q.append((nr,nc))
        infected = True
  if infected:
    minutes += 1
if healthy > 0:
  print(-1)
else:
  print(minutes)
