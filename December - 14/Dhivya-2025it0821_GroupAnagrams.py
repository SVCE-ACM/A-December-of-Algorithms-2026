import sys,collections
d=sys.stdin.buffer.read().decode().split();n=int(d[0]);c=collections.Counter(''.join(sorted(w)) for w in d[1:1+n]);print(len(c),max(c.values()))
