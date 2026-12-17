import sys,heapq
d=list(map(int,sys.stdin.buffer.read().split()));n,M=d[:2];g=[[] for _ in range(n)];indeg=[0]*n
for i in range(M):
 u,v=d[2+2*i:4+2*i];g[u].append(v);indeg[v]+=1
h=[i for i in range(n) if indeg[i]==0];heapq.heapify(h);out=[]
while h:
 u=heapq.heappop(h);out.append(u)
 for v in g[u]:
  indeg[v]-=1
  if indeg[v]==0:heapq.heappush(h,v)
print(' '.join(map(str,out)) if len(out)==n else '-1')
