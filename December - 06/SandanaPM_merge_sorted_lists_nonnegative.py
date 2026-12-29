"""Merge two sorted lists and omit negative values. O(n+m)."""
import sys

def merge(a,b):
    i=j=0; out=[]
    while i<len(a) and j<len(b):
        if a[i]<=b[j]: x=a[i]; i+=1
        else: x=b[j]; j+=1
        if x>=0: out.append(x)
    while i<len(a):
        if a[i]>=0: out.append(a[i])
        i+=1
    while j<len(b):
        if b[j]>=0: out.append(b[j])
        j+=1
    return out

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,m=t[:2]; a=t[2:2+n]; b=t[2+n:2+n+m]
    result=merge(a,b); print(' '.join(map(str,result)) if result else '[]')
if __name__=='__main__':main()
