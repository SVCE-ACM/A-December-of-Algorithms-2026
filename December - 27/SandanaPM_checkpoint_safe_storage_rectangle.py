"""Maximum rectangle in histogram with variable bar widths; output area. O(n)."""
import sys

def largest(h,w,p):
    n=len(h); prev=[-1]*n; nxt=[n]*n; stack=[]
    for i in range(n):
        while stack and h[stack[-1]]>=h[i]: stack.pop()
        prev[i]=stack[-1] if stack else -1; stack.append(i)
    stack=[]
    for i in range(n-1,-1,-1):
        while stack and h[stack[-1]]>=h[i]: stack.pop()
        nxt[i]=stack[-1] if stack else n; stack.append(i)
    pref=[0]
    for x in w: pref.append(pref[-1]+x)
    ans=0
    for i in range(n):
        if prev[i]<p<nxt[i]:
            width=pref[nxt[i]]-pref[prev[i]+1]
            ans=max(ans,h[i]*width)
    return ans

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,p=t[:2]; h=t[2:2+n]; w=t[2+n:2+2*n]
    print(largest(h,w,p))
if __name__=='__main__':main()
