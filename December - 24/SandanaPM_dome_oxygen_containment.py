"""Priority-queue flood fill for 2-D trapped rain water. O(m*n log(m*n))."""
import sys, heapq

def trapped_water(h):
    m=len(h); n=len(h[0]) if m else 0
    if m<3 or n<3:return 0
    seen=[[False]*n for _ in range(m)]; heap=[]
    for r in range(m):
        for c in (0,n-1):
            if not seen[r][c]:seen[r][c]=True; heapq.heappush(heap,(h[r][c],r,c))
    for c in range(n):
        for r in (0,m-1):
            if not seen[r][c]:seen[r][c]=True; heapq.heappush(heap,(h[r][c],r,c))
    ans=0
    while heap:
        level,r,c=heapq.heappop(heap)
        for dr,dc in ((1,0),(-1,0),(0,1),(0,-1)):
            x,y=r+dr,c+dc
            if 0<=x<m and 0<=y<n and not seen[x][y]:
                seen[x][y]=True; ans+=max(0,level-h[x][y]); heapq.heappush(heap,(max(level,h[x][y]),x,y))
    return ans

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if t:
        m,n=t[:2]; vals=t[2:2+m*n]; h=[vals[i*n:(i+1)*n] for i in range(m)]; print(trapped_water(h))
if __name__=='__main__':main()
