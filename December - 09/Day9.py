n,x=map(int,input().split())
arr=list(map(int,input().split()))
left=0
total=0
ans=n+1
for right in range(n):
  total+=arr[right]
  while total>x:
    ans=min(ans,right-left+1)
    total-=arr[left]
    left+=1
print(ans if ans<=n else 0)
