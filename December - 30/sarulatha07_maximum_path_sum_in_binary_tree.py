class Node:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None


n = int(input())
arr = list(map(int, input().split()))

root = None
if n > 0 and arr[0] != -1:
    root = Node(arr[0])

queue = [root]
i = 1

while queue and i < n:
    curr = queue.pop(0)

    if arr[i] != -1:
        curr.left = Node(arr[i])
        queue.append(curr.left)
    i += 1

    if i < n:
        if arr[i] != -1:
            curr.right = Node(arr[i])
            queue.append(curr.right)
        i += 1


best = float('-inf')


def dfs(node):
    global best

    if node is None:
        return 0

    left = max(0, dfs(node.left))
    right = max(0, dfs(node.right))

    total = node.val + left + right

    best = max(best, total)

    return node.val + max(left, right)


dfs(root)
print(best)