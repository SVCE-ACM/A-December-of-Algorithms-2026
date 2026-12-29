"""Count pairs i < j with j-i>1 and a[i]+a[j]==target. O(n^2)."""
import sys

def main():
    data=list(map(int,sys.stdin.buffer.read().split()))
    if not data: return
    n=data[0]; a=data[1:1+n]; target=data[1+n]
    ans=sum(1 for i in range(n) for j in range(i+2,n) if a[i]+a[j]==target)
    print(ans)
if __name__ == '__main__': main()
