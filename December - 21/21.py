print("FUEL FLOW INTERVALS")

n, k = map(int, input("Enter the number of readings and target sum K: ").split())

arr = list(map(int, input("Enter the fuel changes: ").split()))

prefix_sum = 0
count = 0

frequency = {0: 1}

for value in arr:
    prefix_sum += value

    required = prefix_sum - k

    if required in frequency:
        count += frequency[required]

    frequency[prefix_sum] = frequency.get(prefix_sum, 0) + 1

print("Number of valid intervals:", count)
