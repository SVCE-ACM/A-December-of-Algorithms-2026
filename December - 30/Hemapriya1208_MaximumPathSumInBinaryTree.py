class Node:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None


N = int(input())
arr = list(map(int, input().split()))

root = Node(arr[0])
queue = [root]
i = 1
front = 0

while i < N and front < len(queue):
    current = queue[front]
    front += 1

    if i < N:
        if arr[i] != -1:
            current.left = Node(arr[i])
            queue.append(current.left)
        i += 1

    if i < N:
        if arr[i] != -1:
            current.right = Node(arr[i])
            queue.append(current.right)
        i += 1

max_sum = float('-inf')

def dfs(node):
    global max_sum

    if node is None:
        return 0

    left = max(0, dfs(node.left))
    right = max(0, dfs(node.right))

    path_sum = node.val + left + right
    max_sum = max(max_sum, path_sum)

    return node.val + max(left, right)

dfs(root)

print(max_sum)

