import sys
d=list(map(int,sys.stdin.buffer.read().split())); n,m,k=d[:3]; a,b=d[3:3+n],d[3+n:3+n+m]
if n>m:a,b,n,m=b,a,m,n
lo,hi=max(0,k-m),min(k,n)
while lo<=hi:
 i=(lo+hi)//2; j=k-i
 al=a[i-1] if i else -10**30; ar=a[i] if i<n else 10**30
 bl=b[j-1] if j else -10**30; br=b[j] if j<m else 10**30
 if al>br:hi=i-1
 elif bl>ar:lo=i+1
 else:print(max(al,bl));break
