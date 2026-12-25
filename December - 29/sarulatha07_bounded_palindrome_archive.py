
s = input().strip()
L = int(input())

n = len(s)
mod = 1000000007

pal = [[False] * n for _ in range(n)]

for length in range(1, n + 1):
    for i in range(n - length + 1):
        j = i + length - 1

        if s[i] == s[j]:
            if length <= 2 or pal[i + 1][j - 1]:
                pal[i][j] = True

dp = [float('inf')] * (n + 1)
ways = [0] * (n + 1)

dp[0] = 0
ways[0] = 1

for i in range(1, n + 1):
    for j in range(max(0, i - L), i):

        if pal[j][i - 1]:
            cost = dp[j] + 1

            if cost < dp[i]:
                dp[i] = cost
                ways[i] = ways[j]

            elif cost == dp[i]:
                ways[i] = (ways[i] + ways[j]) % mod

print(dp[n], ways[n])
