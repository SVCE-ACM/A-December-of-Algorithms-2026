"""BFS over (word,last_changed_position) states; count shortest valid sequences."""
import sys
from collections import defaultdict,deque
MOD=1_000_000_007

def solve(start,target,words):
    words=set(words)
    if target not in words:return -1,0
    L=len(start); buckets=defaultdict(list)
    for word in words | {start}:
        for p in range(L): buckets[(p,word[:p]+word[p+1:])].append(word)
    initial=(start,-1); dist={initial:0}; ways={initial:1}; q=deque([initial]); best=None; total=0
    while q:
        word,last=q.popleft(); state=(word,last); d=dist[state]
        if best is not None and d>=best: continue
        for p in range(L):
            if p==last: continue
            key=(p,word[:p]+word[p+1:])
            for nxt in buckets[key]:
                if nxt==word: continue
                ns=(nxt,p); nd=d+1
                if nxt==target:
                    if best is None: best=nd
                    if nd==best: total=(total+ways[state])%MOD
                    continue
                if ns not in dist:
                    dist[ns]=nd; ways[ns]=ways[state]; q.append(ns)
                elif dist[ns]==nd: ways[ns]=(ways[ns]+ways[state])%MOD
    return (best,total) if best is not None else (-1,0)

def main():
    lines=sys.stdin.read().split()
    if not lines:return
    start,target=lines[:2]; n=int(lines[2]); words=lines[3:3+n]
    print(*solve(start,target,words))
if __name__=='__main__':main()
