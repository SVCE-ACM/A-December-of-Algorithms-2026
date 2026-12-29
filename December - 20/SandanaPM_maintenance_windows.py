"""Merge inclusive intervals and count total integer hours covered. O(n log n)."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n=t[0]; iv=[tuple(t[i:i+2]) for i in range(1,1+2*n,2)]
    if not iv: print(0,0); return
    iv.sort(); count=0; covered=0; left,right=iv[0]
    for l,r in iv[1:]:
        if l<=right: right=max(right,r)
        else: count+=1; covered+=right-left+1; left,right=l,r
    count+=1; covered+=right-left+1
    print(count,covered)
if __name__=='__main__':main()
