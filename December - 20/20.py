print("MAINTENANCE WINDOWS")

n = int(input("Enter the number of maintenance intervals: "))

intervals = []

print("Enter each interval as: start end")

for _ in range(n):
    l, r = map(int, input().split())
    intervals.append((l, r))

intervals.sort()

merged = []

for start, end in intervals:

    if not merged or start > merged[-1][1]:
        merged.append([start, end])

    else:
        merged[-1][1] = max(merged[-1][1], end)

total_hours = 0

for start, end in merged:
    total_hours += end - start + 1

print(len(merged), total_hours)
