"""Stable sort by string length. Python's sort is stable. O(n log n)."""
import sys

def main():
    lines=sys.stdin.read().split()
    if not lines:return
    n=int(lines[0]); words=lines[1:1+n]
    print(' '.join(sorted(words,key=len)))
if __name__=='__main__':main()
