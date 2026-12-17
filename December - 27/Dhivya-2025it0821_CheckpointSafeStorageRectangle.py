import sys
d=list(map(int,sys.stdin.buffer.read().split()));n,p=d[:2];h=d[2:2+n];w=d[2+n:2+2*n]
parent=list(range(n));size=w[:];active=[False]*n;best=0
def find(x):
 while parent[x]!=x:
  parent[x]=parent[parent[x]];x=parent[x]
 return x
def join(a,b):
 a,b=find(a),find(b)
 if a!=b:parent[b]=a;size[a]+=size[b]
groups={}
for i,x in enumerate(h):groups.setdefault(x,[]).append(i)
for x in sorted(groups,reverse=True):
 for i in groups[x]:
  active[i]=True
  if i and active[i-1]:join(i,i-1)
  if i+1<n and active[i+1]:join(i,i+1)
 if active[p]:best=max(best,x*size[find(p)])
print(best)
