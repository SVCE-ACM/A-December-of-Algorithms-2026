import sys
d=list(map(int,sys.stdin.buffer.read().split())); n=d[0]; s=0; out=[]
for x in d[1:1+n]:s+=x;out.append(str(s))
print(' '.join(out))
