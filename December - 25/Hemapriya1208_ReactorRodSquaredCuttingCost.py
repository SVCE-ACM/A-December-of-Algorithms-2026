L, m = map(int, input().split())

cuts = list(map(int, input().split())) if m > 0 else []

cuts = [0] + sorted(cuts) + [L]

dp = [[0] * (m + 2) for _ in range(m + 2)]

for length in range(2, m + 2):
    for i in range(m + 2 - length):
        j = i + length
        dp[i][j] = float('inf')

        for k in range(i + 1, j):
            cost = (cuts[j] - cuts[i]) ** 2
            dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + cost)

print(dp[0][m + 1])