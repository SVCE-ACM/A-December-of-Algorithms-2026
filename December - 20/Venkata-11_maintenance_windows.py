N = int(input())
intervals = []
merged = []

for i in range(N):
    l,r = map(int,input().split())
    intervals.append([l,r])

intervals.sort()
for i in intervals:
    if not merged:
        merged.append(i)
    else:
        if merged[-1][1] >= i[0]:
            merged[-1][1] = max(merged[-1][1],i[1])
        else:
            merged.append(i)
            
hours = 0
for i in merged:
    add = i[1] - i[0] + 1
    hours = hours + add
length = len(merged)

print(length , hours)
