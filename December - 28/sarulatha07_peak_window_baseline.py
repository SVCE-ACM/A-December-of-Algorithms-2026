
N, K = map(int, input().split())

arr = list(map(int, input().split()))

max_median = float('-inf')
best_index = 0

mid = (K - 1) // 2

for i in range(N - K + 1):
    window = arr[i:i + K]

    window.sort()

    median = window[mid]

    if median > max_median:
        max_median = median
        best_index = i

print(max_median, best_index)
