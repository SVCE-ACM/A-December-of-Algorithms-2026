from sortedcontainers import SortedList

n, k = map(int, input().split())
a = list(map(int, input().split()))

s = SortedList()
best = float('-inf')
idx = 0

for i in range(n):
    s.add(a[i])

    if len(s) > k:
        s.remove(a[i-k])

    if len(s) == k:
        med = s[(k-1)//2]
        if med > best:
            best = med
            idx = i-k+1

print(best, idx)