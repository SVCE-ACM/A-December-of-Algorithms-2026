import sys
d=sys.stdin.buffer.read().decode().split(); n=int(d[0]); print(' '.join(sorted(d[1:1+n],key=len)))
