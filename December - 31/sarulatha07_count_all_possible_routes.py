from functools import lru_cache

n = int(input())
locations = list(map(int, input().split()))
start, finish, fuel = map(int, input().split())

MOD = 10**9 + 7

@lru_cache(None)
def solve(city, fuel):

    if fuel < 0:
        return 0

    count = 1 if city == finish else 0

    for i in range(n):
        if i != city:
            cost = abs(locations[city] - locations[i])

            if fuel >= cost:
                count += solve(i, fuel - cost)

    return count % MOD

print(solve(start, fuel))