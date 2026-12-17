import sys
d=list(map(int,sys.stdin.buffer.read().split()));m,n=d[:2];a=d[2:];seen=[[0]*n for _ in range(m)];count=best=0
for r in range(m):
 for c in range(n):
  if a[r*n+c] and not seen[r][c]:
   count+=1;q=[(r,c)];seen[r][c]=1;size=0
   for x,y in q:
    size+=1
    for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
     u,v=x+dx,y+dy
     if 0<=u<m and 0<=v<n and a[u*n+v] and not seen[u][v]:seen[u][v]=1;q.append((u,v))
   best=max(best,size)
print(count,best)
