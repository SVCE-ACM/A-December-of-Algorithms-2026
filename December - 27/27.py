print("CHECKPOINT-SAFE STORAGE RECTANGLE")

n, p = map(int, input("Enter the number of bars and checkpoint index: ").split())

h = list(map(int, input("Enter the bar heights: ").split()))
w = list(map(int, input("Enter the bar widths: ").split()))

# Prefix sums of widths
prefix = [0] * (n + 1)

for i in range(n):
    prefix[i + 1] = prefix[i] + w[i]

# Previous strictly smaller height
left = [-1] * n
stack = []

for i in range(n):
    while stack and h[stack[-1]] >= h[i]:
        stack.pop()

    if stack:
        left[i] = stack[-1]

    stack.append(i)

# Next strictly smaller height
right = [n] * n
stack = []

for i in range(n - 1, -1, -1):
    while stack and h[stack[-1]] >= h[i]:
        stack.pop()

    if stack:
        right[i] = stack[-1]

    stack.append(i)

maximum_area = 0

for i in range(n):

    start = left[i] + 1
    end = right[i] - 1

    # The rectangle must contain checkpoint P
    if start <= p <= end:

        total_width = prefix[end + 1] - prefix[start]
        area = h[i] * total_width

        maximum_area = max(maximum_area, area)

print(maximum_area)