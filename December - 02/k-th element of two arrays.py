n,m,k=map(int,input().split())
a=list(map(int,input().split()))
b=list(map(int,input().split()))
i=0
j=0
count=0
ans=0
while i<n and j<m:
  if a[i]<b[j]:
    ans=a[i]
    i+=1
  else:
    ans=b[j]
    j+=1
  count+=1
  if count==k:
    break
if count<k:
  while i<n:
    ans=a[i]
    i+=1
    count+=1
    if count==k:
      break
  while j<m:
    ans=b[j]
    j+=1
    count+=1
    if count==k:
      break
print(ans)
