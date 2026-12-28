n = int(input())
points = list(map(int, input().split()))
target = int(input())

count = 0
for i in range(n):
    for j in range(i + 2, n):  # j - i > 1 skips adjacent elements(Neighbours)
        if points[i] + points[j] == target:
            count += 1

print(count)
