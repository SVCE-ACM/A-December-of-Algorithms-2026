import sys
x=list(map(int,sys.stdin.buffer.read().split()))[1:]; n=len(x); i=1
while i<n and x[i]>x[i-1]:i+=1
if i==1 or i==n:print('false');raise SystemExit
j=i
while i<n and x[i]<x[i-1]:i+=1
print('true' if i>j and i<n and all(x[t]>x[t-1] for t in range(i+1,n)) else 'false')
