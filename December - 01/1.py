print("SNACK PAIR COUNTER")

n = int(input("Enter the number of snack packs: "))
points = list(map(int, input("Enter the points: ").split()))
target = int(input("Enter the target sum: "))

count = 0

for i in range(n):
    for j in range(i + 2, n):
        if points[i] + points[j] == target:
            count += 1

print("Number of valid pairs:", count)
