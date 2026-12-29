"""Repeated digit sum (digital root). O(1)."""
import sys

def main():
    s=sys.stdin.read().strip()
    if s:
        n=int(s); print(0 if n==0 else 1+(n-1)%9)
if __name__=='__main__':main()
