print("TWO SUM WITH MINIMUM INDEX DISTANCE")

n, target, d = map(int, input("Enter N, target sum and minimum distance: ").split())
arr = list(map(int, input("Enter the array elements: ").split()))

seen = {}

result = (-1, -1)

for j in range(n):
    i = j - d

    if i >= 0:
        if arr[i] not in seen:
            seen[arr[i]] = i

    required = target - arr[j]

    if required in seen:
        result = (seen[required], j)
        break

print(result[0], result[1])
