print("PEAK WINDOW BASELINE")

n, k = map(int, input("Enter N and window size K: ").split())

arr = list(map(int, input("Enter the sensor readings: ").split()))

# Coordinate compression
values = sorted(set(arr))
rank = {value: i + 1 for i, value in enumerate(values)}

size = len(values)
tree = [0] * (size + 1)

def update(index, value):
    while index <= size:
        tree[index] += value
        index += index & -index

def find_kth(kth):
    index = 0
    bit = 1 << (size.bit_length() - 1)

    while bit:
        next_index = index + bit

        if next_index <= size and tree[next_index] < kth:
            index = next_index
            kth -= tree[next_index]

        bit >>= 1

    return values[index]

# Add the first window
for i in range(k):
    update(rank[arr[i]], 1)

median_position = (k + 1) // 2

best_median = find_kth(median_position)
best_index = 0

# Slide the window
for i in range(k, n):

    outgoing = arr[i - k]
    incoming = arr[i]

    update(rank[outgoing], -1)
    update(rank[incoming], 1)

    current_median = find_kth(median_position)

    if current_median > best_median:
        best_median = current_median
        best_index = i - k + 1

print(best_median, best_index)