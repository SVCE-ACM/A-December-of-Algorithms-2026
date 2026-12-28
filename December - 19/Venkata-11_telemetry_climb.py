n = int(input())
probe = list(map(int,input().split()))

mod = 1000000007

dp = [1] * n
count = [1] * n

for i in range(n):
    for j in range(i):

        if probe[j] < probe[i]:
            if dp[j]+1 > dp[i]:
                dp[i] = dp[j] + 1
                count[i] = count[j]

            elif dp[j] + 1 == dp[i]:
                count[i] = count[i] + count[j]
                count[i] = count[i] % mod

max_len = 0

for i in range(n):
    if dp[i] > max_len:
        max_len = dp[i]

ways = 0

for i in range(n):
    if dp[i] == max_len:
        ways = ways + count[i]
        ways = ways % mod

print(max_len,ways)