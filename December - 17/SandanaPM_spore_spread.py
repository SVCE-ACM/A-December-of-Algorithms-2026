"""Multi-source BFS infection spread. O(m*n)."""
import sys
from collections import deque

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    m,n=t[:2]; vals=t[2:2+m*n]; g=[vals[r*n:(r+1)*n] for r in range(m)]
    q=deque(); healthy=0
    for r in range(m):
      for c in range(n):
        if g[r][c]==2:q.append((r,c,0))
        elif g[r][c]==1:healthy+=1
    minutes=0
    while q:
      r,c,d=q.popleft(); minutes=max(minutes,d)
      for dr,dc in ((1,0),(-1,0),(0,1),(0,-1)):
        x,y=r+dr,c+dc
        if 0<=x<m and 0<=y<n and g[x][y]==1:
          g[x][y]=2; healthy-=1; q.append((x,y,d+1))
    print(minutes if healthy==0 else -1)
if __name__=='__main__':main()
