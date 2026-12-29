"""Filter race order to friends, preserving race order. O(n+m)."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,m=t[:2]; order=t[2:2+n]; friends=set(t[2+n:2+n+m])
    print(' '.join(str(x) for x in order if x in friends))
if __name__=='__main__':main()
