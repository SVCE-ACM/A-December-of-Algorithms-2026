import sys
MOD=1000000007
d=list(map(int,sys.stdin.buffer.read().split()));n=d[0];loc=d[1:1+n];start,finish,fuel=d[1+n:4+n];dp=[[0]*(fuel+1) for _ in range(n)]
for f in range(fuel+1):
 for i in range(n):
  dp[i][f]=(1 if i==finish else 0)
  for j in range(n):
   if i!=j and abs(loc[i]-loc[j])<=f:dp[i][f]=(dp[i][f]+dp[j][f-abs(loc[i]-loc[j])])%MOD
print(dp[start][fuel])
