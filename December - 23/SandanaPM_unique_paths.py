"""Count Hamiltonian paths through every non-obstacle grid cell."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    m,n=t[:2]; grid=[t[2+i*n:2+(i+1)*n] for i in range(m)]
    cells=[]; start=end=-1
    for r in range(m):
        for c in range(n):
            if grid[r][c]!=-1:
                idx=len(cells); cells.append((r,c))
                if grid[r][c]==1:start=idx
                elif grid[r][c]==2:end=idx
    k=len(cells); pos={cell:i for i,cell in enumerate(cells)}; adj=[[] for _ in range(k)]
    for i,(r,c) in enumerate(cells):
        for dr,dc in ((1,0),(-1,0),(0,1),(0,-1)):
            j=pos.get((r+dr,c+dc))
            if j is not None:adj[i].append(j)
    full=(1<<k)-1; memo={}
    def dfs(u,mask):
        if u==end:return int(mask==full)
        key=(u,mask)
        if key in memo:return memo[key]
        ans=0
        for v in adj[u]:
            bit=1<<v
            if not mask&bit:ans+=dfs(v,mask|bit)
        memo[key]=ans; return ans
    print(dfs(start,1<<start))
if __name__=='__main__':main()
