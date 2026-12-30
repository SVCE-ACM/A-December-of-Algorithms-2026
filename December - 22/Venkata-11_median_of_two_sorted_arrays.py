n,m = map(int,input().split())
arr1 = list(map(int,input().split()))

arr2 = list(map(int,input().split()))

arr = []

i = 0
j = 0

while i<n and j<m:
    if arr1[i] < arr2[j]:
        arr.append(arr1[i])
        i = i + 1
    else:
        arr.append(arr2[j])
        j = j + 1

while i < n:
    arr.append(arr1[i])
    i = i + 1

while j < m:
    arr.append(arr2[j])
    j = j + 1

total = n + m
if total % 2 == 1:
    mid = total // 2
    print(float(arr[mid]))

else:
    mid1 = total // 2
    mid2 = mid1 - 1
    ans = (arr[mid1] + arr[mid2]) / 2
    print(float(ans))