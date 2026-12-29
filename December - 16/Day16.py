
MOD = 1000000007
n, T = map(int, input().split())
coins = list(map(int, input().split()))
dp = [float('inf')] * (T + 1)
ways = [0] * (T + 1)
dp[0] = 0
ways[0] = 1
for coin in coins:
    for j in range(coin, T + 1):
        dp[j] = min(dp[j], dp[j - coin] + 1)
        ways[j] = (ways[j] + ways[j - coin]) % MOD
if dp[T] == float('inf'):
    print(-1, 0)
else:
    print(dp[T], ways[T])
