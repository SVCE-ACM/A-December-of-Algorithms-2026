"""Largest lower median across fixed-size windows; earliest start on ties. O(n log range)."""
import sys

def solve(a,k):
    vals=sorted(set(a)); lo,hi=0,len(vals)-1; rank=(k+2)//2
    def possible(x):
        threshold=vals[x]; good=0
        # In a window, lower median >= threshold iff at least ceil(k/2) entries >= threshold.
        for i,v in enumerate(a):
            good += v>=threshold
            if i>=k:good -= a[i-k]>=threshold
            if i>=k-1 and good>=rank:return True
        return False
    while lo<hi:
        mid=(lo+hi+1)//2
        if possible(mid):lo=mid
        else:hi=mid-1
    med=vals[lo]
    for i in range(len(a)-k+1):
        if sum(v>=med for v in a[i:i+k])>=rank:return med,i
    return med,0

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,k=t[:2]; a=t[2:2+n]; print(*solve(a,k))
if __name__=='__main__':main()
