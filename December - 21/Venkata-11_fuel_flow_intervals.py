N,K = map(int,input().split())
arr = list(map(int,input().split()))

count = 0
for i in range(N):
    sum = 0
    for j in range(i,N):
        sum = sum + arr[j]
        if sum == K:
            count = count + 1

print(count)
        
