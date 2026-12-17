import sys
MOD=1000000007
z=sys.stdin.buffer.read().decode().split();s=z[0];L=int(z[1]);n=len(s);pal=[[False]*n for _ in range(n)]
for length in range(1,n+1):
 for i in range(n-length+1):
  j=i+length-1;pal[i][j]=s[i]==s[j] and (length<3 or pal[i+1][j-1])
inf=10**9;dp=[inf]*(n+1);cnt=[0]*(n+1);dp[0]=0;cnt[0]=1
for i in range(n):
 for j in range(i,min(n,i+L)):
  if pal[i][j]:
   v=dp[i]+1
   if v<dp[j+1]:dp[j+1],cnt[j+1]=v,cnt[i]
   elif v==dp[j+1]:cnt[j+1]=(cnt[j+1]+cnt[i])%MOD
print(dp[n],cnt[n])
