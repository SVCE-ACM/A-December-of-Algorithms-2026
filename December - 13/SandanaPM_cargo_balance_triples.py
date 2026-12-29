"""Count distinct value-multiset triples summing to zero. O(n^2) time, O(1) extra space."""
import sys
from collections import Counter

def count_triples(a):
    a=sorted(a); n=len(a); ans=0
    for i in range(n-2):
        if i and a[i]==a[i-1]: continue
        left,right=i+1,n-1
        while left<right:
            total=a[i]+a[left]+a[right]
            if total<0:left+=1
            elif total>0:right-=1
            else:
                ans+=1; lv,rv=a[left],a[right]
                while left<right and a[left]==lv:left+=1
                while left<right and a[right]==rv:right-=1
    return ans

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if t: print(count_triples(t[1:1+t[0]]))
if __name__=='__main__':main()
