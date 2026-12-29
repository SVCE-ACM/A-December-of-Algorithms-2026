n,m=map(int,input().split())
list1=list(map(int,input().split())) if n>0 else []
list2=list(map(int,input().split())) if m>0 else []
i=0
j=0
result=[]
while i<n and j<m:
  if list1[i]<0:
    i+=1
  elif list2[j]<0:
    j+=1
  elif list1[i]<=list2[j]:
    result.append(list1[i])
    i+=1
  else:
    result.append(list2[j])
    j+=1
while i<n:
  if list1[i]>=0:
    result.append(list1[i])
  i+=1
while j<m:
  if list2[j]>=0:
    result.append(list2[j])
  j+=1
if len(result)==0:
  print("[]")
else:
  print(*result)
    
    
