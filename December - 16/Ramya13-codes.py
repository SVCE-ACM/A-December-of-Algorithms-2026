MOD = 1000000007
INF = float('inf')

N, T = map(int, input().split())
a = list(map(int, input().split()))

dp = [INF] * (T + 1)
ways = [0] * (T + 1)

dp[0] = 0
ways[0] = 1

for i in range(N):
    for j in range(a[i], T + 1):

        dp[j] = min(dp[j], dp[j - a[i]] + 1)

        ways[j] = (ways[j] + ways[j - a[i]]) % MOD

if dp[T] == INF:
    print(-1, 0)
else:
    print(dp[T], ways[T])