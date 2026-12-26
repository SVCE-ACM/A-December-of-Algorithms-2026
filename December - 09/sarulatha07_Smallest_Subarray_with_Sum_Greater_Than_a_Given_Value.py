n,x=map(int,input().split())
arr=list(map(int,input().split()))
left=0
s=0
ans=n+1
for right in range(n):
    s+=arr[right]
    while s>x:
        ans=min(ans,right-left+1)
        s-=arr[left]
        left+=1
if(ans==n+1):
    print(0)
else:
    print(ans)
