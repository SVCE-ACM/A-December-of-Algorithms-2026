MOD = 10**9 + 7

n = int(input())
locations = list(map(int, input().split()))
start, finish, fuel = map(int, input().split())

dp = [[0] * (fuel + 1) for _ in range(n)]

for f in range(fuel + 1):
    for i in range(n):
        dp[i][f] = 1 if i == finish else 0

        for j in range(n):
            cost = abs(locations[i] - locations[j])

            if i != j and cost <= f:
                dp[i][f] = (dp[i][f] + dp[j][f - cost]) % MOD

print(dp[start][fuel])