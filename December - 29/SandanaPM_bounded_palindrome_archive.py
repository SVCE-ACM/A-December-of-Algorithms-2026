"""Minimum bounded-length palindromic partition and number of optimal partitions."""
import sys
MOD=1_000_000_007

def solve(s,L):
    n=len(s); pal=[[False]*n for _ in range(n)]
    for i in range(n-1,-1,-1):
        for j in range(i,min(n,i+L)):
            pal[i][j]=(s[i]==s[j] and (j-i<2 or pal[i+1][j-1]))
    best=[10**9]*(n+1); ways=[0]*(n+1); best[0]=0; ways[0]=1
    for start in range(n):
        if best[start]==10**9: continue
        for end in range(start,min(n,start+L)):
            if pal[start][end]:
                cand=best[start]+1
                if cand<best[end+1]: best[end+1]=cand; ways[end+1]=ways[start]
                elif cand==best[end+1]: ways[end+1]=(ways[end+1]+ways[start])%MOD
    return best[n],ways[n]

def main():
    lines=sys.stdin.read().split()
    if lines:print(*solve(lines[0],int(lines[1])))
if __name__=='__main__':main()
