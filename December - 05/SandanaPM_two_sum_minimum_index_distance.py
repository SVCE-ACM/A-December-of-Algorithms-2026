"""Return lexicographically earliest valid (j first, then i) pair. O(n)."""
import sys

def solve(a,target,d):
    earliest={}; best=None
    for j in range(d,len(a)):
        i=j-d; earliest.setdefault(a[i],i)
        need=target-a[j]
        if need in earliest:
            cand=(j,earliest[need])
            if best is None or cand<best: best=cand
        # The first encountered j is necessarily the minimum j; still keep generic comparison.
    return (-1,-1) if best is None else (best[1],best[0])

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,target,d=t[:3]; a=t[3:3+n]
    i,j=solve(a,target,d); print(i,j)
if __name__=='__main__':main()
