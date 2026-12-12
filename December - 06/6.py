print("MERGE TWO SORTED LISTS")

n, m = map(int, input("Enter the sizes of the two lists: ").split())

list1 = []
list2 = []

if n > 0:
    list1 = list(map(int, input("Enter the first sorted list: ").split()))

if m > 0:
    list2 = list(map(int, input("Enter the second sorted list: ").split()))

i = 0
j = 0
result = []

while i < n and j < m:
    if list1[i] <= list2[j]:
        if list1[i] >= 0:
            result.append(list1[i])
        i += 1
    else:
        if list2[j] >= 0:
            result.append(list2[j])
        j += 1

while i < n:
    if list1[i] >= 0:
        result.append(list1[i])
    i += 1

while j < m:
    if list2[j] >= 0:
        result.append(list2[j])
    j += 1

if result:
    print(*result)
else:
    print("[]")
    