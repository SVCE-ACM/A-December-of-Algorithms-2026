print("SMALLEST SUBARRAY WITH SUM GREATER THAN X")

n, x = map(int, input("Enter the array size and target value: ").split())
arr = list(map(int, input("Enter the array elements: ").split()))

left = 0
current_sum = 0
minimum_length = n + 1

for right in range(n):
    current_sum += arr[right]

    while current_sum > x:
        minimum_length = min(minimum_length, right - left + 1)
        current_sum -= arr[left]
        left += 1

if minimum_length == n + 1:
    print(0)
else:
    print(minimum_length)