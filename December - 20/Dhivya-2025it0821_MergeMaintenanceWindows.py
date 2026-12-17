import sys
d=list(map(int,sys.stdin.buffer.read().split()));n=d[0];a=sorted((d[i],d[i+1]) for i in range(1,2*n,2));merged=[]
for l,r in a:
 if merged and l<=merged[-1][1]:merged[-1]=(merged[-1][0],max(merged[-1][1],r))
 else:merged.append((l,r))
print(len(merged),sum(r-l+1 for l,r in merged))
