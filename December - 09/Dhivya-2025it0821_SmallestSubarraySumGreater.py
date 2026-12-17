import sys
d=list(map(int,sys.stdin.buffer.read().split())); n,x=d[:2]; a=d[2:2+n]; left=total=0; best=n+1
for right,v in enumerate(a):
 total+=v
 while total>x:best=min(best,right-left+1);total-=a[left];left+=1
print(0 if best==n+1 else best)
