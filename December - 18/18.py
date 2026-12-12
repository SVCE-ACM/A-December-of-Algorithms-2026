import heapq

print("MODULE BOOT ORDER")

n, m = map(int, input("Enter number of modules and dependencies: ").split())

graph = [[] for _ in range(n)]
indegree = [0] * n

print("Enter each dependency as: module_a module_b")

for _ in range(m):
    a, b = map(int, input().split())
    graph[a].append(b)
    indegree[b] += 1

# Min-heap gives the lexicographically smallest order.
heap = []

for i in range(n):
    if indegree[i] == 0:
        heapq.heappush(heap, i)

order = []

while heap:
    node = heapq.heappop(heap)
    order.append(node)

    for neighbour in graph[node]:
        indegree[neighbour] -= 1

        if indegree[neighbour] == 0:
            heapq.heappush(heap, neighbour)

if len(order) == n:
    print(*order)
else:
    print(-1)
    