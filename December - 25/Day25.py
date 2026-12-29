L, m = map(int, input().split())
cuts = list(map(int, input().split())) if m > 0 else []
cuts = [0] + sorted(cuts) + [L]
n = len(cuts)
dp = [[0] * n for _ in range(n)]
for length in range(2, n):
    for i in range(n - length):
        j = i + length
        dp[i][j] = float('inf')
        for k in range(i + 1, j):
            cost = (cuts[j] - cuts[i]) ** 2
            cost += dp[i][k] + dp[k][j]
            dp[i][j] = min(dp[i][j], cost)
print(dp[0][n - 1])
