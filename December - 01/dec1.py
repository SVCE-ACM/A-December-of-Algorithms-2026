n=int(input())
a=[]
st=input()
t=int(input())
for i in st:
  if i.isdigit():
    a.append(int(i))
c=0
for i in range(n):
  if(a[i]==''):
    continue
  for j in range(n):
    if (j==(i-1) or j==i or j==(i+1) or a[j]==''):
      continue
    if(a[i]+a[j])==t:
      c+=1
  a[i]=''
print(c)  