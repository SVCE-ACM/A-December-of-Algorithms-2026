"""Minimum-length subarray with sum > target; supports negative values via prefix sums + deque. O(n)."""
import sys
from collections import deque

def shortest(a,target):
    pref=[0]
    for x in a: pref.append(pref[-1]+x)
    q=deque(); ans=len(a)+1
    for i,p in enumerate(pref):
        while q and p-pref[q[0]]>target:
            ans=min(ans,i-q.popleft())
        while q and pref[q[-1]]>=p: q.pop()
        q.append(i)
    return 0 if ans>len(a) else ans

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,target=t[:2]; a=t[2:2+n]; print(shortest(a,target))
if __name__=='__main__':main()
