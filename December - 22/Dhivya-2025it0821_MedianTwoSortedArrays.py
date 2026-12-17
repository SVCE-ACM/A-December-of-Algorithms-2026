import sys
d=list(map(int,sys.stdin.buffer.read().split()));m,n=d[:2];a=d[2:2+m];b=d[2+m:2+m+n]
if m>n:a,b,m,n=b,a,n,m
lo,hi=0,m;half=(m+n+1)//2
while lo<=hi:
 i=(lo+hi)//2;j=half-i
 al=a[i-1] if i else -10**30;ar=a[i] if i<m else 10**30
 bl=b[j-1] if j else -10**30;br=b[j] if j<n else 10**30
 if al>br:hi=i-1
 elif bl>ar:lo=i+1
 else:
  left=max(al,bl)
  if (m+n)%2:ans=left
  else:ans=(left+min(ar,br))/2
  print(f'{ans:.5f}');break
