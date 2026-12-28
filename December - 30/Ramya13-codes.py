import sys
sys.setrecursionlimit(200000)
n = int(input())
a = list(map(int, input().split()))

if a[0] == -1:
    print(0)
    sys.exit()

nodes = [None if x == -1 else x for x in a]
left = [-1] * n
right = [-1] * n
q = [0]
j = 1

for i in q:
    if j < n:
        left[i] = j if nodes[j] is not None else -1
        if left[i] != -1:
            q.append(j)
        j += 1

    if j < n:
        right[i] = j if nodes[j] is not None else -1
        if right[i] != -1:
            q.append(j)
        j += 1

ans = float('-inf')
stack = [(0, False)]
gain = {}

while stack:
    u, visited = stack.pop()

    if visited:
        l = max(0, gain.get(left[u], 0))
        r = max(0, gain.get(right[u], 0))

        ans = max(ans, nodes[u] + l + r)
        gain[u] = nodes[u] + max(l, r)

    else:
        stack.append((u, True))
        if right[u] != -1:
            stack.append((right[u], False))
        if left[u] != -1:
            stack.append((left[u], False))

print(ans)