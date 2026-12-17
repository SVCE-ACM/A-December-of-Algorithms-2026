import sys
d=list(map(int,sys.stdin.buffer.read().split())); n,T,D=d[:3]; a=d[3:]; seen={}
for j in range(n):
 i=j-D
 if i>=0 and a[i] not in seen:seen[a[i]]=i
 if T-a[j] in seen:print(seen[T-a[j]],j);break
else:print(-1,-1)
