"""Print inclusive running sums. O(n) time, O(1) auxiliary space."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n=t[0]; a=t[1:1+n]; total=0; out=[]
    for x in a: total+=x; out.append(str(total))
    print(' '.join(out))
if __name__=='__main__':main()
