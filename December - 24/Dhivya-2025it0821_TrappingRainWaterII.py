import sys,heapq
d=list(map(int,sys.stdin.buffer.read().split()));m,n=d[:2];g=[d[2+i*n:2+(i+1)*n] for i in range(m)]
if m<3 or n<3:print(0);raise SystemExit
q=[];seen=[[0]*n for _ in range(m)]
for i in range(m):
 for j in (0,n-1):heapq.heappush(q,(g[i][j],i,j));seen[i][j]=1
for j in range(1,n-1):
 for i in (0,m-1):heapq.heappush(q,(g[i][j],i,j));seen[i][j]=1
ans=0
while q:
 h,x,y=heapq.heappop(q)
 for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
  u,v=x+dx,y+dy
  if 0<=u<m and 0<=v<n and not seen[u][v]:
   seen[u][v]=1;nh=max(h,g[u][v]);ans+=max(0,h-g[u][v]);heapq.heappush(q,(nh,u,v))
print(ans)
