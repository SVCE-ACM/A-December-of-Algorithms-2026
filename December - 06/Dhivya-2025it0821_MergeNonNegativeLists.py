import sys
d=list(map(int,sys.stdin.buffer.read().split())); n,m=d[:2]; a=d[2:2+n]; b=d[2+n:2+n+m]
c=sorted(x for x in a+b if x>=0); print(' '.join(map(str,c)) if c else '[]')
