n, k = map(int, input().split())
arr = list(map(int, input().split()))

max_median = float('-inf')
best_index = 0

for i in range(n - k + 1):
    window = sorted(arr[i:i + k])

    median = window[(k - 1) // 2]

    if median > max_median:
        max_median = median
        best_index = i

print(max_median, best_index)
