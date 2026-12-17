import sys
d=list(map(int,sys.stdin.buffer.read().split()));L,m=d[:2];cuts=[0]+sorted(d[2:2+m])+[L];dp=[[0]*(m+2) for _ in range(m+2)]
for length in range(2,m+2):
 for i in range(m+2-length):
  j=i+length;dp[i][j]=min((cuts[j]-cuts[i])**2+dp[i][k]+dp[k][j] for k in range(i+1,j)) if j>i+1 else 0
print(dp[0][m+1])
