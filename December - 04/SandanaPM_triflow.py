"""Check for strictly increasing, decreasing, increasing phases. O(n)."""
import sys

def is_trionic(a):
    n=len(a); i=1
    while i<n and a[i]>a[i-1]: i+=1
    if i==1 or i==n:return False
    peak=i
    while i<n and a[i]<a[i-1]: i+=1
    if i==peak or i==n:return False
    valley=i
    while i<n and a[i]>a[i-1]: i+=1
    return i==n and valley<n

def main():
    v=list(map(int,sys.stdin.buffer.read().split()))
    if v: print('true' if is_trionic(v[1:1+v[0]]) else 'false')
if __name__=='__main__':main()
