"""Lexicographically smallest topological ordering using min-heap. O((N+M)logN)."""
import sys,heapq

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,m=t[:2]; edges=t[2:2+2*m]; g=[[] for _ in range(n)]; indeg=[0]*n
    for i in range(0,len(edges),2):
        a,b=edges[i:i+2]; g[a].append(b); indeg[b]+=1
    q=[i for i in range(n) if indeg[i]==0]; heapq.heapify(q); out=[]
    while q:
        u=heapq.heappop(q); out.append(u)
        for v in g[u]:
            indeg[v]-=1
            if indeg[v]==0:heapq.heappush(q,v)
    print(' '.join(map(str,out)) if len(out)==n else -1)
if __name__=='__main__':main()
