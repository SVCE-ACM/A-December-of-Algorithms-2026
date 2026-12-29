MOD = 10**9 + 7
s = input().strip()
L = int(input())
n = len(s)
pal = [bytearray(n) for _ in range(n)]
for i in range(n - 1, -1, -1):
    for j in range(i, n):
        if s[i] == s[j]:
            if j - i <= 1 or pal[i + 1][j - 1]:
                pal[i][j] = 1
INF = float('inf')
dp = [INF] * (n + 1)
ways = [0] * (n + 1)
dp[0] = 0
ways[0] = 1
for end in range(1, n + 1):
    for start in range(max(0, end - L), end):
        if pal[start][end - 1]:
            segments = dp[start] + 1
            if segments < dp[end]:
                dp[end] = segments
                ways[end] = ways[start]
            elif segments == dp[end]:
                ways[end] = (ways[end] + ways[start]) % MOD
print(dp[n], ways[n])
