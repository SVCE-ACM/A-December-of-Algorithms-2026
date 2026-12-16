
n, t = map(int, input().split())
arr = list(map(int, input().split()))

mod = 1000000007
inf = float('inf')

dp_min = [inf] * (t + 1)
dp_count = [0] * (t + 1)

dp_min[0] = 0
dp_count[0] = 1

for coin in arr:
    for i in range(coin, t + 1):
        dp_min[i] = min(dp_min[i], dp_min[i - coin] + 1)
        dp_count[i] = (dp_count[i] + dp_count[i - coin]) % mod

if dp_min[t] == inf:
    print(-1, 0)
else:
    print(dp_min[t], dp_count[t])
