n = int(input())

intervals = []

for _ in range(n):
    l, r = map(int, input().split())
    intervals.append([l, r])

intervals.sort()

merged = []

for interval in intervals:
    if not merged or interval[0] > merged[-1][1]:
        merged.append(interval)
    else:
        merged[-1][1] = max(merged[-1][1], interval[1])

total = 0

for l, r in merged:
    total += r - l + 1

print(len(merged), total)