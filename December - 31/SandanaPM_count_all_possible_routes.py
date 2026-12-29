"""Count routes with fuel budget; cities may be revisited. O(n^2*fuel)."""
import sys
from functools import lru_cache
MOD=1_000_000_007

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n=t[0]; loc=t[1:1+n]; start,finish,fuel=t[1+n:4+n]
    @lru_cache(None)
    def count(city,remaining):
        ways=1 if city==finish else 0
        for nxt in range(n):
            if nxt!=city:
                cost=abs(loc[city]-loc[nxt])
                if cost<=remaining: ways+=count(nxt,remaining-cost)
        return ways%MOD
    print(count(start,fuel))
if __name__=='__main__':main()
