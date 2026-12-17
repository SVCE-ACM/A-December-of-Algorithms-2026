import sys
MOD=1000000007
a=list(map(int,sys.stdin.buffer.read().split()[1:]));n=len(a);L=[1]*n;C=[1]*n
for i in range(n):
 for j in range(i):
  if a[j]<a[i]:
   if L[j]+1>L[i]:L[i],C[i]=L[j]+1,C[j]
   elif L[j]+1==L[i]:C[i]=(C[i]+C[j])%MOD
k=max(L);print(k,sum(C[i] for i in range(n) if L[i]==k)%MOD)
