n,m=map(int,input().split())
order=list(map(int,input().split()))
friends_id=list(map(int,input().split()))

result=[]

for i in order:
    for j in friends_id:
        if i==j:
            result.append(i)

print(*result)