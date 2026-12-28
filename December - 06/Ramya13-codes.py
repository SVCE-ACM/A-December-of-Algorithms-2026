
n, m = map(int, input().split())

list1 = list(map(int, input().split())) if n > 0 else []
list2 = list(map(int, input().split())) if m > 0 else []

list1 = [x for x in list1 if x >= 0]
list2 = [x for x in list2 if x >= 0]

merged = []
i = j = 0

while i < len(list1) and j < len(list2):
    if list1[i] <= list2[j]:
        merged.append(list1[i])
        i += 1
    else:
        merged.append(list2[j])
        j += 1

merged.extend(list1[i:])
merged.extend(list2[j:])

if merged:
    print(*merged)
else:
    print("[]")
