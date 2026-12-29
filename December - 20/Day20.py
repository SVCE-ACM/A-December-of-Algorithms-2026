n = int(input())
arr = []
for _ in range(n):
    l, r = map(int, input().split())
    arr.append([l, r])
arr.sort()
merged = []
for l, r in arr:
    if not merged or l > merged[-1][1]:
        merged.append([l, r])
    else:
        merged[-1][1] = max(merged[-1][1], r)
count = len(merged)
total = 0
for l, r in merged:
    total += r - l + 1
print(count, total)
