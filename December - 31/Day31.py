MOD = 10**9 + 7
n = int(input())
locations = list(map(int, input().split()))
start, finish, fuel = map(int, input().split())
def dp(city, remaining):
    if remaining < 0:
        return 0
    ans = 1 if city == finish else 0
    for next_city in range(n):
        if next_city != city:
            cost = abs(locations[city] - locations[next_city])
            if cost <= remaining:
                ans += dp(next_city, remaining - cost)
                ans %= MOD
    return ans
from functools import lru_cache
dp = lru_cache(None)(dp)
print(dp(start, fuel))
