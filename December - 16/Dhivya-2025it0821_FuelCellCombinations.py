import sys
MOD=1000000007
d=list(map(int,sys.stdin.buffer.read().split()));n,T=d[:2];coins=d[2:2+n];ways=[0]*(T+1);ways[0]=1;inf=10**9;mn=[inf]*(T+1);mn[0]=0
for c in coins:
 for t in range(c,T+1):ways[t]=(ways[t]+ways[t-c])%MOD;mn[t]=min(mn[t],mn[t-c]+1)
print('-1 0' if mn[T]==inf else f'{mn[T]} {ways[T]}')
