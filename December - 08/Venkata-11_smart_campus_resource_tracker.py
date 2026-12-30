N = int(input())
registratiion = list(map(int, input().split()))
total=[0]*N

for i in range(N):
    for j in range(0,i+1):
        total[i]=total[i]+registratiion[j]

for i in range(N):
    print(total[i], end = " ")
