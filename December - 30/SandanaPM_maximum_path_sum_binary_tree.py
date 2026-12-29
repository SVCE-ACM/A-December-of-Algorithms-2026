"""Maximum path sum in level-order binary tree; -1 denotes a missing child."""
import sys

def main():
    vals=list(map(int,sys.stdin.buffer.read().split()))
    if not vals:return
    n=vals[0]; a=vals[1:1+n]
    if not a or a[0]==-1:print(0);return
    # Parse level-order tokens using a queue: each real node consumes up to two tokens.
    from collections import deque
    left=[-1]*n; right=[-1]*n; q=deque([0]); token=1
    while q and token<n:
        u=q.popleft()
        if token<n:
            if a[token]!=-1: left[u]=token; q.append(token)
            token+=1
        if token<n:
            if a[token]!=-1: right[u]=token; q.append(token)
            token+=1
    # Iterative postorder avoids recursion-depth problems.
    order=[]; stack=[(0,False)]
    while stack:
        u,done=stack.pop()
        if done:order.append(u);continue
        stack.append((u,True))
        if right[u]!=-1:stack.append((right[u],False))
        if left[u]!=-1:stack.append((left[u],False))
    down=[0]*n; ans=-10**30
    for u in order:
        l=max(0,down[left[u]]) if left[u]!=-1 else 0
        r=max(0,down[right[u]]) if right[u]!=-1 else 0
        ans=max(ans,a[u]+l+r); down[u]=a[u]+max(l,r)
    print(ans)
if __name__=='__main__':main()
