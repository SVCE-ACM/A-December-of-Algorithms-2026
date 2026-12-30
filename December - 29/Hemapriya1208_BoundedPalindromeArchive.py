s = input().strip()
L = int(input())

n = len(s)
MOD = 10**9 + 7

pal = [[False] * n for _ in range(n)]

for i in range(n - 1, -1, -1):
    for j in range(i, n):
        if s[i] == s[j]:
            if j - i <= 1 or pal[i + 1][j - 1]:
                pal[i][j] = True

dp = [float('inf')] * (n + 1)
ways = [0] * (n + 1)

dp[0] = 0
ways[0] = 1

for i in range(1, n + 1):
    for j in range(max(0, i - L), i):
        if pal[j][i - 1]:
            new_count = dp[j] + 1

            if new_count < dp[i]:
                dp[i] = new_count
                ways[i] = ways[j]

            elif new_count == dp[i]:
                ways[i] = (ways[i] + ways[j]) % MOD

print(dp[n], ways[n])