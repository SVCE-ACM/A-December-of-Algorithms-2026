n, k = map(int, input().split())
arr = list(map(int, input().split()))
def check(x):
    prefix = [0] * (n + 1)
    for i in range(n):
        prefix[i + 1] = prefix[i] + (1 if arr[i] >= x else -1)
    for i in range(n - k + 1):
        if prefix[i + k] - prefix[i] > 0:
            return i
    return -1
low = min(arr)
high = max(arr)
best = low
best_index = 0
while low <= high:
    mid = (low + high) // 2
    index = check(mid)
    if index != -1:
        best = mid
        best_index = index
        low = mid + 1
    else:
        high = mid - 1
print(best, best_index)
