import sys,collections
d=list(map(int,sys.stdin.buffer.read().split()));n,k=d[:2];cur=ans=0;c=collections.Counter({0:1})
for x in d[2:2+n]:cur+=x;ans+=c[cur-k];c[cur]+=1
print(ans)
