n, t = map(int, input().split())
coins = list(map(int, input().split()))

mod = 10**9 + 7
inf = float('inf')

dp = [inf] * (t + 1)
ways = [0] * (t + 1)

dp[0] = 0
ways[0] = 1

for coin in coins:
    for j in range(coin, t + 1):
        if dp[j - coin] != inf:
            dp[j] = min(dp[j], dp[j - coin] + 1)

        ways[j] = (ways[j] + ways[j - coin]) % mod

if dp[t] == inf:
    print(-1, 0)
else:
    print(dp[t], ways[t])
