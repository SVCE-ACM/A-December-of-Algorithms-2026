"""Count contiguous subarrays with sum K using prefix-frequency map. O(n)."""
import sys
from collections import defaultdict

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,k=t[:2]; a=t[2:2+n]; freq=defaultdict(int); freq[0]=1; s=ans=0
    for x in a:
        s+=x; ans+=freq[s-k]; freq[s]+=1
    print(ans)
if __name__=='__main__':main()
