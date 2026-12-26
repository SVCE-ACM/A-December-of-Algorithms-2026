n,t,d=map(int,input().split())
a=list(map(int,input().split()))
ans=[-1,-1]
for j in range(n):
    for i in range(n):
        if j-i>=d and a[i]+a[j]==t:
            ans=[i,j]
            break
    if ans[0]!=-1:
        break

print(*ans)