"""Group anagrams; print number of groups and maximum group size. O(total chars)."""
import sys
from collections import Counter

def main():
    t=sys.stdin.read().split()
    if not t:return
    n=int(t[0]); words=t[1:1+n]
    groups=Counter(tuple(sorted(w)) for w in words)
    print(len(groups),max(groups.values(),default=0))
if __name__=='__main__':main()
