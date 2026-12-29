"""Unordered combinations with unlimited use of each denomination. O(N*T)."""
import sys

def main():
    t=list(map(int,sys.stdin.buffer.read().split()))
    if not t:return
    n,target=t[:2]; coins=t[2:2+n]
    inf=target+1; best=[inf]*(target+1); best[0]=0
    combinations=[0]*(target+1); combinations[0]=1
    for coin in coins:
        for amount in range(coin,target+1):
            best[amount]=min(best[amount],best[amount-coin]+1)
            combinations[amount]=(combinations[amount]+combinations[amount-coin])%1_000_000_007
    print('-1 0' if best[target]==inf else f'{best[target]} {combinations[target]}')
if __name__=='__main__':main()
