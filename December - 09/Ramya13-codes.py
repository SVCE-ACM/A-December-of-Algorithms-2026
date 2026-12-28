n, x = map(int, input().split())
arr = list(map(int, input().split()))

left = 0
curr_sum = 0
min_len = n + 1

for right in range(n):
    curr_sum += arr[right]

    while curr_sum > x:
        min_len = min(min_len, right - left + 1)
        curr_sum -= arr[left]
        left += 1

if min_len == n + 1:
    print(0)
else:
    print(min_len)