N = int(input())
tree = list(map(int,input().split()))

queue = [0]
pos = 1
left = [-1] * N
right = [-1] * N

for i in queue:
    if pos<N:
        if tree[pos] != -1:
            left[i] = pos
            queue.append(pos)
        pos = pos + 1
    
    if pos < N:
        if tree[pos] != -1:
            right[i] = pos
            queue.append(pos)
        pos = pos + 1

stack = [0]
order = []

while stack:
    a = stack.pop()
    order.append(a)

    if left[a] != -1:
        stack.append(left[a])
    
    if right[a] != -1:
        stack.append(right[a])

best = [0] * N
max_sum = float('-inf')

for node in reversed(order):
    l = 0
    r = 0

    if left[node] != -1:
        l = max(0,best[left[node]])

    if right[node] != -1:
        r = max(0,best[right[node]])
    
    total =tree[node] + l + r
    max_sum = max(max_sum,total)
    best[node] = max(l,r) + tree[node]

print(max_sum)


        