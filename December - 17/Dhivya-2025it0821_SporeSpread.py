import sys,collections
d=list(map(int,sys.stdin.buffer.read().split()));m,n=d[:2];a=d[2:];q=collections.deque();healthy=0
for r in range(m):
 for c in range(n):
  if a[r*n+c]==2:q.append((r,c,0))
  elif a[r*n+c]==1:healthy+=1
last=0
while q:
 r,c,last=q.popleft()
 for dr,dc in ((1,0),(-1,0),(0,1),(0,-1)):
  u,v=r+dr,c+dc
  if 0<=u<m and 0<=v<n and a[u*n+v]==1:a[u*n+v]=2;healthy-=1;q.append((u,v,last+1))
print(-1 if healthy else last)
