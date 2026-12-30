N = int(input())
arr = input().split()
l1 = []
l2 = []
count = 0
for i in range(N):
    l1.append(sorted(arr[i]))

for i in l1:
    if i not in l2:
        l2.append(i)

j=0
arr1 = [0]*N

for i in l2:
    if l1.count(i) >= 1:
        count += 1
        arr1[j] = l1.count(i)
        j = j+1

print(count,max(arr1))


    
