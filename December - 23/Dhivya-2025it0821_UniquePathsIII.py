import sys
d=list(map(int,sys.stdin.buffer.read().split()));m,n=d[:2];g=[d[2+i*n:2+(i+1)*n] for i in range(m)];sx=sy=need=0
for i in range(m):
 for j in range(n):
  if g[i][j]!=-1:need+=1
  if g[i][j]==1:sx,sy=i,j
def dfs(x,y,left):
 if not(0<=x<m and 0<=y<n) or g[x][y]==-1:return 0
 if g[x][y]==2:return int(left==1)
 g[x][y]=-1;ans=sum(dfs(x+dx,y+dy,left-1) for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)));g[x][y]=0
 return ans
print(dfs(sx,sy,need))
