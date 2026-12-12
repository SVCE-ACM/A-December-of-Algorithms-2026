print("MAXIMUM PATH SUM IN A BINARY TREE")

n = int(input("Enter the number of level-order tokens: "))

values = list(map(int, input("Enter the level-order values (-1 for missing nodes): ").split()))

# Create the tree using arrays
left = [-1] * n
right = [-1] * n

if values[0] != -1:

    queue = [0]
    index = 1
    front = 0

    while front < len(queue) and index < n:

        parent = queue[front]
        front += 1

        # Left child
        if index < n:

            if values[index] != -1:
                left[parent] = index
                queue.append(index)

            index += 1

        # Right child
        if index < n:

            if values[index] != -1:
                right[parent] = index
                queue.append(index)

            index += 1

# Iterative postorder traversal
stack = [(0, False)]
gain = [0] * n

maximum_sum = float('-inf')

while stack:

    node, visited = stack.pop()

    if node == -1:
        continue

    if not visited:

        stack.append((node, True))

        if right[node] != -1:
            stack.append((right[node], False))

        if left[node] != -1:
            stack.append((left[node], False))

    else:

        left_gain = max(0, gain[left[node]]) if left[node] != -1 else 0
        right_gain = max(0, gain[right[node]]) if right[node] != -1 else 0

        current_value = values[node]

        current_path = current_value + left_gain + right_gain

        maximum_sum = max(maximum_sum, current_path)

        gain[node] = current_value + max(left_gain, right_gain)

print(maximum_sum)
