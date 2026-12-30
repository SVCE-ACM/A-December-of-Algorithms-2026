n, x = map(int, input().split())
arr = list(map(int, input().split()))

left = 0
total = 0
ans = n + 1

for right in range(n):
    total += arr[right]

    while total > x:
        ans = min(ans, right - left + 1)
        total -= arr[left]
        left += 1

if ans == n + 1:
    print(0)
else:
    print(ans)
     