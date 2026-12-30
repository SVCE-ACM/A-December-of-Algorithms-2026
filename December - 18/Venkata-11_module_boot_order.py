import heapq

N,M = map(int,input().split())
heap = []
output = []
dependencies = [[] for i in range(N)]
indegree = [0]*N

for i in range(M):
    a,b = map(int,input().split())
    dependencies[a].append(b)
    indegree[b] = indegree[b] + 1


for i in range(N):
    if indegree[i]==0:
        heapq.heappush(heap,i)

while heap:
    x = heapq.heappop(heap)
    output.append(x)

    for i in dependencies[x]:
        indegree[i] = indegree[i] - 1

        if indegree[i] == 0:
            heapq.heappush(heap,i)

if len(output) == N:
    print(*output)
else:
    print("-1")

