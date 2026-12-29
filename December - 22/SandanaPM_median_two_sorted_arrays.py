"""Median of two sorted arrays in O(log(min(m,n)))."""
import sys

def median(a,b):
    if len(a)>len(b):return median(b,a)
    m,n=len(a),len(b); lo,hi=0,m
    while lo<=hi:
        i=(lo+hi)//2; j=(m+n+1)//2-i
        al=float('-inf') if i==0 else a[i-1]; ar=float('inf') if i==m else a[i]
        bl=float('-inf') if j==0 else b[j-1]; br=float('inf') if j==n else b[j]
        if al<=br and bl<=ar:
            left=max(al,bl)
            return float(left) if (m+n)%2 else (left+min(ar,br))/2
        if al>br:hi=i-1
        else:lo=i+1
    raise ValueError('Both arrays cannot be empty')

def main():
    lines=sys.stdin.read().splitlines()
    if not lines:return
    m,n=map(int,lines[0].split()); pos=1
    a=list(map(int,lines[pos].split())) if m else []; pos+=bool(m)
    b=list(map(int,lines[pos].split())) if n else []
    print(f'{median(a,b):.5f}')
if __name__=='__main__':main()
