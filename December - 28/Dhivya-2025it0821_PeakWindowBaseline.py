import sys
from bisect import bisect_left
d=list(map(int,sys.stdin.buffer.read().split()));n,k=d[:2];a=d[2:2+n];s=sorted(a[:k]);best=s[(k-1)//2];idx=0
for i in range(1,n-k+1):
 old=a[i-1];pos=bisect_left(s,old);s.pop(pos);s.insert(bisect_left(s,a[i+k-1]),a[i+k-1]);v=s[(k-1)//2]
 if v>best:best,idx=v,i
print(best,idx)
