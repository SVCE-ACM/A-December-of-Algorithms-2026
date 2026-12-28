n = int(input())
intervals = []

for i in range(n):
    l, r = map(int, input().split())
    intervals.append([l, r])

intervals.sort()

count = 0
total = 0

start, end = intervals[0]

for i in range(1, n):
    l, r = intervals[i]

    if l <= end:
        end = max(end, r)
    else:
        count += 1
        total += end - start + 1
        start, end = l, r

count += 1
total += end - start + 1

print(count, total)