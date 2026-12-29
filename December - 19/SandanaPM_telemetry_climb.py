"""Length and count of index-distinct longest increasing subsequences. O(n log n)."""
import sys,bisect
MOD=1_000_000_007
class BIT:
    def __init__(self,n): self.t=[(0,0)]*(n+1)
    def query(self,i):
        best=(0,0)
        while i:
            x=self.t[i]
            if x[0]>best[0]:best=x
            elif x[0]==best[0]:best=(best[0],(best[1]+x[1])%MOD)
            i-=i&-i
        return best
    def update(self,i,val):
        while i<len(self.t):
            x=self.t[i]
            if val[0]>x[0]:self.t[i]=val
            elif val[0]==x[0]:self.t[i]=(x[0],(x[1]+val[1])%MOD)
            i+=i&-i

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n=t[0]; a=t[1:1+n]; vals=sorted(set(a)); bit=BIT(len(vals))
    for x in a:
        r=bisect.bisect_left(vals,x)+1; length,count=bit.query(r-1)
        bit.update(r,(length+1,count if length else 1))
    print(*bit.query(len(vals)))
if __name__=='__main__':main()
