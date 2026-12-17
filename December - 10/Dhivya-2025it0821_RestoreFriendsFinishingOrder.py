import sys
d=list(map(int,sys.stdin.buffer.read().split())); n,m=d[:2]; order=d[2:2+n]; friends=set(d[2+n:2+n+m])
print(' '.join(map(str,[x for x in order if x in friends])))
