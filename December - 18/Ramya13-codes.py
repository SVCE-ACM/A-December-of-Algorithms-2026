import heapq

n, m = map(int, input().split())

adj = [[] for _ in range(n)]
indegree = [0] * n

for _ in range(m):
    a, b = map(int, input().split())
    adj[a].append(b)
    indegree[b] += 1

q = []

for i in range(n):
    if indegree[i] == 0:
        heapq.heappush(q, i)

ans = []

while q:
    node = heapq.heappop(q)
    ans.append(node)

    for nei in adj[node]:
        indegree[nei] -= 1

        if indegree[nei] == 0:
            heapq.heappush(q, nei)

if len(ans) == n:
    print(*ans)
else:
    print(-1)