import sys
a=sorted(map(int,sys.stdin.buffer.read().split()[1:]));n=len(a);ans=0
for i in range(n-2):
 if i and a[i]==a[i-1]:continue
 l,r=i+1,n-1
 while l<r:
  s=a[i]+a[l]+a[r]
  if s<0:l+=1
  elif s>0:r-=1
  else:
   ans+=1;lv,rv=a[l],a[r]
   while l<r and a[l]==lv:l+=1
   while l<r and a[r]==rv:r-=1
print(ans)
