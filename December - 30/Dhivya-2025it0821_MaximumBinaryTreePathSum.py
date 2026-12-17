import sys
sys.setrecursionlimit(300000)
d=list(map(int,sys.stdin.buffer.read().split()));N=d[0];t=d[1:1+N]
if not t or t[0]==-1:print(0);raise SystemExit
nodes=[None if x==-1 else [x,None,None] for x in t];q=[0];k=1
for i in q:
 if nodes[i] is None:continue
 for side in (1,2):
  if k<N:
   if nodes[k] is not None:q.append(k);nodes[i][side]=k
   k+=1
best=-10**30
def dfs(i):
 global best
 if i is None:return 0
 v,l,r=nodes[i];a=max(0,dfs(l));b=max(0,dfs(r));best=max(best,v+a+b);return v+max(a,b)
dfs(0);print(best)
