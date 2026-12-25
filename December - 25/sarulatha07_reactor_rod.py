
L, m = map(int, input().split())

cuts = [0] + list(map(int, input().split())) + [L]
cuts.sort()

n = len(cuts)

dp = [[0] * n for _ in range(n)]

for length in range(2, n):
    for i in range(n - length):
        j = i + length
        dp[i][j] = float('inf')

        for k in range(i + 1, j):
            cost = (cuts[j] - cuts[i]) ** 2 + dp[i][k] + dp[k][j]

            dp[i][j] = min(dp[i][j], cost)

print(dp[0][n - 1])
