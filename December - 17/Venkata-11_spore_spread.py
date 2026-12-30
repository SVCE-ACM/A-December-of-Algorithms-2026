from collections import deque

n,m = map(int,input().split())
queue = deque()
healthy = 0
minutes = 0
grid = []

for i in range(n):
    row = list(map(int,input().split()))
    grid.append(row)

    for j in range(m):
        if grid[i][j]==2:
            queue.append((i,j))
        elif grid[i][j]==1:
            healthy = healthy + 1

if not queue:
    print("0")
    exit()

directions = [(-1,0),(1,0),(0,-1),(0,1)]

while queue and healthy > 0:
    length = len(queue)
    spred = False

    for infected in range(length):
        i,j = queue.popleft()

        for qi,qj in directions:
            ni = i + qi
            nj = j + qj

            if 0<=ni<n and 0<=nj<m:
                if grid[ni][nj]==1:
                    grid[ni][nj]=2
                    healthy = healthy - 1
                    queue.append((ni,nj))
                    spread = True
    if spread:
        minutes = minutes + 1

if healthy > 0:
    print("-1")
else:
    print(minutes)

