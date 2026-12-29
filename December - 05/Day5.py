n,t,d=map(int,input().split())
a=list(map(int,input().split()))
seen={}
i=0
j=0
for j in range(d,n):
  i=j-d
  if a[i] not in seen:
    seen[a[i]]=i
  needed=t-a[j]
  if needed in seen:
    print(seen[needed],j)
    break
else:
  print("-1,-1")
