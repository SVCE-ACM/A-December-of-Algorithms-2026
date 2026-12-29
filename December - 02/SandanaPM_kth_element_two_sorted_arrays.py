"""Find the 1-based kth element of two sorted arrays in O(log(min(n,m)))."""
import sys

def kth(a,b,k):
    if len(a)>len(b): return kth(b,a,k)
    n,m=len(a),len(b)
    lo,hi=max(0,k-m),min(k,n)
    while lo<=hi:
        i=(lo+hi)//2; j=k-i
        if i<n and j>0 and b[j-1]>a[i]: lo=i+1
        elif i>0 and j<m and a[i-1]>b[j]: hi=i-1
        else:
            left=[]
            if i: left.append(a[i-1])
            if j: left.append(b[j-1])
            return max(left)
    raise ValueError('Invalid k or unsorted input')

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,m,k=t[:3]; a=t[3:3+n]; b=t[3+n:3+n+m]
    print(kth(a,b,k))
if __name__=='__main__':main()
