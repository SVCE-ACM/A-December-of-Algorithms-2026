import heapq
n,m = map(int,input().split())
graph = [[] for _ in range(n)]
indegree = [0] * n
for _ in range(m):
  a,b = map(int,input().split())
  graph[a].append(b)
  indegree[b] += 1
q = []
for i in range(n):
  if indegree[i] == 0:
    heapq.heappush(q,i)
result = []
while q:
  node = heapq.heappop(q)
  result.append(node)
  for neighbor in graph[node]:
    indegree[neighbor] -= 1
    if indegree[neighbor] == 0:
      heapq.heappush(q,neighbor)
if len(result)  == n:
  print(*result)
else:
  print(-1)
