print("MEDIAN OF TWO SORTED ARRAYS")

m, n = map(int, input("Enter the sizes of the two arrays: ").split())

a = []
b = []

if m > 0:
    a = list(map(int, input("Enter the first sorted array: ").split()))

if n > 0:
    b = list(map(int, input("Enter the second sorted array: ").split()))

# Binary search on the smaller array
if len(a) > len(b):
    a, b = b, a

m = len(a)
n = len(b)

left = 0
right = m

while left <= right:
    partition_a = (left + right) // 2
    partition_b = (m + n + 1) // 2 - partition_a

    max_left_a = float('-inf') if partition_a == 0 else a[partition_a - 1]
    min_right_a = float('inf') if partition_a == m else a[partition_a]

    max_left_b = float('-inf') if partition_b == 0 else b[partition_b - 1]
    min_right_b = float('inf') if partition_b == n else b[partition_b]

    if max_left_a <= min_right_b and max_left_b <= min_right_a:

        if (m + n) % 2 == 1:
            median = max(max_left_a, max_left_b)
        else:
            median = (
                max(max_left_a, max_left_b) +
                min(min_right_a, min_right_b)
            ) / 2

        break

    elif max_left_a > min_right_b:
        right = partition_a - 1

    else:
        left = partition_a + 1

print(f"{median:.5f}")