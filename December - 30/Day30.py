from collections import deque
n = int(input())
arr = list(map(int, input().split()))
values = [arr[0]]
left = [-1]
right = [-1]
q = deque([0])
pos = 1
while q and pos < n:
    parent = q.popleft()
    if pos < n:
        if arr[pos] != -1:
            values.append(arr[pos])
            left.append(-1)
            right.append(-1)
            child = len(values) - 1
            left[parent] = child
            q.append(child)
        pos += 1
    if pos < n:
        if arr[pos] != -1:
            values.append(arr[pos])
            left.append(-1)
            right.append(-1)
            child = len(values) - 1
            right[parent] = child
            q.append(child)
        pos += 1
down = [0] * len(values)
ans = float('-inf')
for i in range(len(values) - 1, -1, -1):
    l = left[i]
    r = right[i]
    left_gain = max(0, down[l]) if l != -1 else 0
    right_gain = max(0, down[r]) if r != -1 else 0
    current = values[i] + left_gain + right_gain
    ans = max(ans, current)
    down[i] = values[i] + max(left_gain, right_gain)
print(ans)
