MOD = 10**9 + 7

n = int(input())
arr = list(map(int, input().split()))

dp = [1] * n
count = [1] * n

for i in range(n):
    for j in range(i):
        if arr[j] < arr[i]:

            if dp[j] + 1 > dp[i]:
                dp[i] = dp[j] + 1
                count[i] = count[j]

            elif dp[j] + 1 == dp[i]:
                count[i] = (count[i] + count[j]) % MOD

max_len = max(dp)
total = 0

for i in range(n):
    if dp[i] == max_len:
        total = (total + count[i]) % MOD

print(max_len, total)