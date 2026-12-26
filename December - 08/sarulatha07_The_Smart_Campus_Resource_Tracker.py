n=int(input())
registrations=list(map(int,input().split()))
sum=0
result=[]
for i in range(n):
    sum=sum+registrations[i]
    result.append(sum)
print(*result)    

