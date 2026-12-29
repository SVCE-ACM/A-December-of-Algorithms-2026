"""Minimum sum of squared segment lengths for a given set of cut positions. O(m^3) DP."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    length,m=t[:2]; cuts=sorted(t[2:2+m]); p=[0]+cuts+[length]; n=len(p)
    dp=[[0]*n for _ in range(n)]
    for gap in range(2,n):
        for i in range(n-gap):
            j=i+gap; best=10**30; segment=p[j]-p[i]
            for k in range(i+1,j):best=min(best,dp[i][k]+dp[k][j]+segment*segment)
            dp[i][j]=best
    print(dp[0][-1])
if __name__=='__main__':main()
