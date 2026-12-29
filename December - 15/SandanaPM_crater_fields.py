"""Count 4-connected components of 1s and report largest area. O(m*n)."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    m,n=t[:2]; vals=t[2:2+m*n]; grid=[vals[r*n:(r+1)*n] for r in range(m)]
    seen=set(); comps=largest=0
    for r in range(m):
      for c in range(n):
        if grid[r][c] and (r,c) not in seen:
          comps+=1; stack=[(r,c)]; seen.add((r,c)); area=0
          while stack:
            x,y=stack.pop(); area+=1
            for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
              nx,ny=x+dx,y+dy
              if 0<=nx<m and 0<=ny<n and grid[nx][ny] and (nx,ny) not in seen:
                seen.add((nx,ny)); stack.append((nx,ny))
          largest=max(largest,area)
    print(comps,largest)
if __name__=='__main__':main()
