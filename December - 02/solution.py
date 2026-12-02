n = int(input())
arr1 = list(map(int, input().split()))

m = int(input())
arr2 = list(map(int, input().split()))

k = int(input())

i = 0
j = 0
count = 0
answer = 0

while i < n and j < m:
    if arr1[i] <= arr2[j]:
        answer = arr1[i]
        i += 1
    else:
        answer = arr2[j]
        j += 1

    count += 1

    if count == k:
        break

while count < k and i < n:
    answer = arr1[i]
    i += 1
    count += 1

while count < k and j < m:
    answer = arr2[j]
    j += 1
    count += 1

print(answer)