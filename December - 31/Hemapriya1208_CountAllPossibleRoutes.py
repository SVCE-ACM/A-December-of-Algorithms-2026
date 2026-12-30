n = int(input())
locations = list(map(int, input().split()))
start, finish, fuel = map(int, input().split())

MOD = 10**9 + 7

dp = [[-1] * (fuel + 1) for _ in range(n)]

def count_routes(city, remaining):
    if dp[city][remaining] != -1:
        return dp[city][remaining]

    ways = 1 if city == finish else 0

    for i in range(n):
        cost = abs(locations[city] - locations[i])

        if i != city and cost <= remaining:
            ways += count_routes(i, remaining - cost)
            ways %= MOD

    dp[city][remaining] = ways

    return ways

print(count_routes(start, fuel))
