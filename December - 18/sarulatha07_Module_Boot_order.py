
import heapq

n, m = map(int, input().split())

graph = [[] for _ in range(n)]
indegree = [0] * n

for i in range(m):
    a, b = map(int, input().split())
    graph[a].append(b)
    indegree[b] += 1

heap = []

for i in range(n):
    if indegree[i] == 0:
        heapq.heappush(heap, i)

result = []

while heap:
    node = heapq.heappop(heap)
    result.append(node)

    for neighbor in graph[node]:
        indegree[neighbor] -= 1

        if indegree[neighbor] == 0:
            heapq.heappush(heap, neighbor)

if len(result) == n:
    print(*result)
else:
    print(-1)
