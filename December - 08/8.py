print("SMART CAMPUS RESOURCE TRACKER")

n = int(input("Enter the number of hours: "))
arr = list(map(int, input("Enter registrations for each hour: ").split()))

total = 0
result = []

for value in arr:
    total += value
    result.append(total)

print(*result)
