m,n = map(int, input().split())
region = []

fields = 0
max_area = 0

for i in range(m):
    row = list(map(int,input().split()))
    region.append(row)

def dfs(i,j):
    if i<0 or j<0 or i>m-1 or j>n-1:
        return 0

    if region[i][j]==0:
        return 0

    region[i][j]=0
    area = 1

    area = area + dfs(i-1,j)
    area = area + dfs(i+1,j)
    area = area + dfs(i,j+1)
    area = area + dfs(i,j-1)

    return area

for i in range(m):
    for j in range(n):
        if region[i][j]==1:
            fields = fields +1
            area = dfs(i,j)

            max_area = max(area,max_area)

print(fields,max_area)